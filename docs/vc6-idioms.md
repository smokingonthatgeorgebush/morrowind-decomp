# VC6 idioms that decide a match

Same logic, different bytes. Every example below is from a function that
actually matches in this repository (or from the in-progress compiler,
`ScriptCompiler::compileFunction`). When a diff won't close, check your
source against the relevant pattern here; then read the original assembly
again and use `diff_function.py`'s diagnosis to see *why* it differs
(register allocation, frame layout, branch layout, or real structure).

## Calling conventions

VC6 x86: `__thiscall` passes `this` in `ecx`, stack args are pushed
right-to-left and the callee pops them (`ret 4` per arg). The compiler's
own helpers show the standard shapes:

```cpp
bool ScriptCompiler::ParseArgument();      // thiscall, no args
void ReportScriptError(ScriptCompiler*, const char*, ...);  // cdecl, caller pops
```

A thiscall member call is always `mov ecx,<this>; call`. If your compile
emits a different register order, the allocation will converge only after
the surrounding function matches.

## strcpy / memcpy / strlen

VC6 inlines all three with `rep` instructions under /O2. There is no
special construct to find — plain `strcpy`/`memcpy` produce them:

```asm
or   ecx,0xffffffff     ; strlen: ecx = -1
xor  eax,eax
repnz scas al,BYTE PTR es:[edi]
not  ecx
sub  edi,ecx            ; edi = end of string
mov  eax,ecx
shr  ecx,0x2
rep  movs DWORD PTR es:[edi],DWORD PTR ds:[esi]   ; memcpy body
mov  ecx,eax
and  ecx,0x3
rep  movs BYTE PTR es:[edi],BYTE PTR ds:[esi]
```

Fixed-size small copies (4 bytes) are plain loads and stores — never a
loop.

## Pointer arithmetic order

The original frequently loads the *length before the buffer* in emit
expressions. Writing the expression the other way round changes the load
order and breaks the match:

```cpp
// produces  mov eax,[len]; mov ecx,[buf]; ...
*(unsigned short*)(m_iCompiledScriptLength + m_pucScriptBuffer) = value;
// NOT
*(unsigned short*)(m_pucScriptBuffer + m_iCompiledScriptLength) = value;
```

When a diff shows the same store but the two `mov` loads swapped, flip
the addends.

## Loops

The choice of loop construct is visible in the bytes.

* A scan like "count parens in the rest of the line" compiles to a loop
  with a test at the top *and* a reload at the bottom — a plain
  `while (*pc) { ...; pc++; }`:

  ```cpp
  int iParens = 0;
  const char* pc = m_acCommandBuffer + m_iCommandIndex;
  while (*pc) {
      if (*pc == '(') iParens++;
      else if (*pc == ')') iParens--;
      pc++;
  }
  ```

* `while (ParseArgument()) { body }` compiles to test / body / test —
  not a do-while.

* An early exit inside the loop changes the whole shape: `break` + one
  statement after the loop differs from `return` inside it. Try both.

* A search that preloads zero:

  ```cpp
  T* pResult = 0;
  for (...) { if (...) { pResult = p; break; } }
  return pResult;      // the 0 stays in a register across the loop
  ```

## Conditionals and bools

* `return x ? true : false;` gives a bare `setne al`;
  `return x != 0;` gives `neg/sbb/neg` or `xor` + `setne`.
* Testing one flag bit: `(flags >> 11) & 1` gives `shr; test cl,1`;
  `flags & 0x800` gives `test dh,8`. Match the original's spelling.
* The original sometimes checks the same thing twice (an inlined bit
  test kept in `al` and tested again after another check) — reproduce
  the redundant test; removing it "for cleanliness" breaks the match.

## Switches

VC6 lowers a big switch into range checks, jump tables, and byte-mapping
tables (one byte per case value, indexing a deduplicated jump table).
Consequences:

* The tree shape depends only on the *set of case values*. If your tree
  differs, a case value is missing or extra — not a case ordering issue.
* Identical case bodies written as one group (`case A: case B:`) become
  ONE block, and every table entry for those values points at it.
* Two separate groups with the same body become two blocks, and VC6
  cross-jumps the later one's tail into the first. Keep the grouping the
  original has; merging groups changes the table sizes.
* `case X: default: break;` merges into the switch's exit code.

## The inlining budget

VC6 /Ob2 has a per-function inlining budget. A large function inlines a
helper for the first N uses and *calls* an out-of-line copy afterwards
(`UI_GetPaletteColour` inlines a constructor in 36 cases, calls it in
the last 13). The switch point depends on the helper's source size, so
reshape it (named locals, a reference local at the call site) until the
original's switch point appears in your build.

Nesting counts too. When the original *calls* `DecRefCount` (0x00404630)
inside an inlined destructor but inlines it elsewhere in the same
function, put the `delete` in a one-line inline helper
(`static inline void DeleteEffect(VisualEffect* p) { delete p; }`). The
extra level pushes the destructor's reference drops out of line and
leaves the rest alone (`VFXManager::Remove`).

In a very large function the limit that bites is the running total, not
the budget. The total starts at the caller's own front-end size, and each
inlined site adds the callee's size; a nested callee bigger than 40 counts
twice. Once the total passes 35000, every later site becomes a call, even a
one-line getter, so the original calls out-of-line copies of everything
after that point (`Script::executeScriptOpCode` crosses it inside Move). To
move the cut, change the front-end size before it. Approximate costs: a
call +6, a field read +4, a field read turned into a getter +25, and a
named temporary +5. Log the total with a patched copy of C2.DLL rather than
estimating it. Sites after the cut add nothing. VC6 never inlines a
constructor that builds a by-value argument.

A nested callee gets a share, not the whole budget: when an inline site at
one level is accepted, each callee inside it may use
`(remaining budget - its own size) / sites left at that level`, where the
sites left include the current one and every later inline call in the
function, however small. A site over 40 that is bigger than its share
becomes a call. So when the original *calls* `GetAttachment` (0x004e4bc0)
inside the first `GetAttachedMobileObject()` but inlines it everywhere
else, the function has more inline sites than your version. Small getters
count as sites (`pMobile->GetReference()` instead of `pMobile->m_pReference`,
`GetBaseObject()`), which is how `Reference::UpdateEquippedModel` reaches 14
sites and refuses it. To inline one lookup but call the next, write the
first as a direct `GetAttachment(...)` (judged against the full budget, not
a share). Log the counts with the patched C2.DLL; the target count is
usually exact to one site.

The declared cost of a getter in a shared header matters as much as its use.
`NiNode::GetAt` (0x0041ca30) is inlined in small functions and called in large
ones, always with the node as `this`, so the node's own getter must be the dear
one: `if (m_kChildren.GetSize() <= i) return 0; return m_kChildren.GetAt(i);`
over an array of `NiPointer`s whose `GetAt` returns a reference. A flat
`i < m_uiSize ? m_apChildren[i] : 0` stays below 40 and is always inlined. Check
such a change against every user of the header at once. The `BodyPartManager`
constructor then also needs its real accessors (`SetNode`, `SetRotation`,
`GetLocalPosition`): each is one more site, and they bring the share down.

A smart pointer that ends every path as null should lose its final release. If
yours keeps it, look for a search loop written out in the function: moving the
loop to a helper that returns the found link can let VC6 fold the release
(`BodyPart::CreateNode`).

## Which variable is the base in `p[i]`

When both the pointer and the index are register variables, VC6 makes the
one it numbered later the base and the other the index. Variables are
numbered at their first use in the function: an initialiser counts, a bare
declaration does not. With `char* pcBuffer = Get();` at the top and the
counter first used in a later loop, `p[i]` comes out as `[i+buffer]`
(`mov cl,[esi+ebx]`, i in esi). For the original's `[buffer+i]`, give the
counter an initialiser above the buffer's (`int iWeather = 0;` before
`char* pcBuffer = Get();`). The spelling (`p[i]`, `*(p + i)`, `i[p]`) and
the declaration order make no difference.

`NiPointer` has no copy constructor, so
`NiPointer<NiNode> spNode = pOther->m_spNode;` copies the pointer without
taking a reference. If the original increments the count, construct from
the raw pointer: `NiPointer<NiNode> spNode = (NiNode*)pOther->m_spNode;`.

## Shapes that show an inlined helper

- Blocks moved far away from the code that jumps to them often come from an
  early `return` in an inlined helper, not from a `goto` or an `else`
  (`ReplaceBone`, which warns and returns false).
- `if (p && IsKindOf(p, A)) ... else if (p && IsKindOf(p, B))` leaves a second
  null test only when the whole chain is in an inlined helper.
- `int i = size; while (i--)` in a helper gives `mov eax,size; test; lea
  esi,[eax-1]`. An unsigned counter does not.
- A loop with a running pointer that also reads `m_akParts[i].m_pFemale` gets two
  induction pointers (`Armor::SetupBodyParts`).
- A type test that is not inlined shows its declaration: a member gives `mov
  ecx,p; push rtti; call`, a static function pushes both.

## Stack frames and SEH

Every function with a C++ object and exceptions starts:

```asm
push 0xffffffff          ; the state slot
push <handler>           ; .text$x handler stub address
mov  eax,fs:[0]
push eax
mov  fs:[0],esp
sub  esp,<locals>
```

The local object's size, the local slot order, and where the `-1` store
lands are all decided by declaration order and lifetimes. When the
diagnosis says "stack offset / frame layout", compare which locals exist
and their first-use order with the original.

## String literals and float constants

The match tool checks literal *contents*, not addresses. Your literal
must byte-match what the original's pointer leads to — including the
quirks. The script compiler's error strings really are

```cpp
"Script %s\nYou need to enter a value on line %d?\r\nCompiled script not saved!"
```

with `\n` and `\r\n` inside, and a few of them end without the suffix.
Float constants like `0.0f` and `1.0f` are compared by their four bytes.

## Reproduce the original's bugs

If the original passes the wrong argument (or a leftover register value)
to a variadic call, your source must do the same — the bytes are the
artifact. `ScriptCompiler::compileFunction` case 0x105 passes
`iParens` where the format expects the script name, and case 0x106
passes `kParser.m_iError`. Faithful, not beautiful.

## The debugging loop, tightened

1. `python3 tools/diff_function.py 0xADDRESS` — now prints a diagnosis
   after the diff: the first six mismatches classified, a tally, and
   which category to fix next.
2. Fix *structural* differences first (different mnemonics, missing or
   extra instructions). Frame layout second. Register allocation last —
   it is function-wide and usually converges once the rest matches.
3. After any shared-header change: `python3 tools/rederive_units.py
   <files> --apply`, then a full `build_and_match.py` run.

## Inlined siblings and argument order (TES3File)

* The same error block twice, with both success paths moved to the end of the
  function, is a sibling method inlined twice. `WriteChunkData` is just
  `int e = Write(&header, 8); if (e) return e; return Write(data, size);`.
  Writing the two checks out by hand never produces that layout.
* A method that calls an inlined reader and then tests the member itself
  (`GetFirstSubrecord(); if (!m_header.m_uiTag || ...)`) ignores the return
  value. Using the return value changes where the failure path jumps.
* For `add eax,-16` followed by a compare against a member, store to the
  member and compare the member, not a local copy.
* A global argument pushed *before* the preceding parameter is loaded points
  to an inline wrapper with a **default argument** equal to that global
  (`CreateFileStream(path, mode, uiSize = g_uiFileStreamBufferSize)`).
  Passing the global at the call site, or inside the wrapper body, loads the
  parameter first.

* `if (list) { ... delete list; }` that calls `RemoveAll` before
  `operator delete` is a plain `delete` of a class with an inline destructor
  (`~StlList() { RemoveAll(); }`). With its constructor left out of line,
  `new StlList()` also gives the EH state per allocation.

## Record writers (`SaveRecordSpecific`)

* Chunk tags are multi-character constants written reversed: `'EMAN'` puts
  `NAME` in the file.
* `lstrlenA` stays a call through the import; `strlen` is inlined as
  `repnz scas`. Both appear in one function, so copy what each site does.
* A pointer stored to the stack and never reread, with the vtable reloaded,
  means the source repeats `pEntry->m_pObject->...` instead of keeping a local.
* `this` and a parameter swapped between `ebx` and `ebp` around a list loop:
  keep the owning object in the local (`SpellList* p = m_pAbilities;`), not a
  pointer or reference to its embedded list.

## Record readers (`LoadObjectSpecific`)

* Most share one loop: read the first tag, then `while (iTag) { switch ...;
  if (!pFile->HasNextSubrecord()) break; iTag = pFile->GetNextSubrecord(); }`.
  Birthsign and the leveled lists use `do { switch (GetNextSubrecord()) }
  while (HasNextSubrecord());` instead (no `test eax,eax` before the switch).
* `g_kThreadSafeStringBuffer.Get()` called before the record tag is compared
  means both are locals declared ahead of the `if`.
* Case blocks come out in source order, which is not the file's chunk order.
* A struct with a constructor cannot be an unnamed local type (C2639).

## Find-or-append list setters

* When eax holds the node at every exit, the setter returns it:
  `p = Find(t); if (p) { p->m_pValue = v; return p; } p = new Node(t, v);
  Append(p); return p;`. A `void` version is 2 bytes longer.
* An allocation made after the node's fields are stored belongs inside a second
  constructor, not in the `new` expression's arguments.

## Zeroing a small struct, and reusing accessors

* `xor eax,eax` followed by several `mov [reg+n],eax` is `memset`; separate
  `= 0` assignments store immediates and come out longer.
  With many separate `= 0` stores VC6 may also keep 0 in a callee-saved
  register for the whole function (`xor ebp,ebp`, `cmp reg,ebp` instead of
  `test reg,reg`); `memset(p, 0, sizeof(*p))` avoids that
  (`Reference::SetTravelDestination`).
* Before writing out an attachment search with a type test, look for a matched
  accessor in the same file: it is often what got inlined.

## Summing calls

* `a() + b() + c()` may call in another order than written. To call left to
  right, accumulate: `int i = a(); i += b(); i += c(); return i;`.

## Loop tails, deletes and constructor stores

* A search loop ending `je out; jmp top` (instead of `jne top`) came out of
  `if (p) { do { ... } while ((p = Next()) != 0); }`, not a `for` loop.
* `delete p` null-checks only when the type has a destructor. A `free` of a
  member followed by an unchecked `delete` was written out by hand.
* `if (a) delete x; else delete y; y = 0;` (x and y one union) stores the zero
  on every path.
* In a derived constructor, assigning members in the body puts the stores
  after the vtable store; an initializer list can move them before it.

## Struct assignment

* A copy that moves each field and skips the padding comes from a
  user-defined `operator=` on the element type. A plain POD assignment
  becomes `rep movsd`, and padding declared as a member gets copied.

## Duplicating a string in both arms

* When both arms of an `if` begin with the same virtual call and the original
  loads the vtable before the branch, keep the string copy as
  `char* p = malloc(...); strcpy(p, s); slot = p;`. Nesting `strcpy(malloc())`
  in one expression, or moving the copy into a helper, changes registers or
  size.

## Vtable shape and dead stores

* A table can end before the base class header does: `BaseObject`'s has nine
  slots (to 0x20). A `ret 4` "override" past that is the next table's deleting
  destructor, so check the slot's pop size across several real tables.
* Two stores to the same byte surviving (`mov [x],0; mov [x],al`) came from
  `memset(&m_ucType, 0, 1);` before the assignment; a plain `= 0` is removed.

## Trivial accessors and folded thunks (generated)

`tools/gen_tiny_getters.py` recognises the small call-free function shapes
and generates exact C++ for them, verifying each against the exe. The idioms
behind them:

| Original bytes | C++ that produces them |
|---|---|
| `mov eax,[ecx+off]; ret` | `int Get() { return m_i; }` |
| `lea eax,[ecx+off]; ret` | `char* Get() { return m_ac + off; }` |
| `xor eax,eax; mov ax,[ecx+off]; ret` | `int Get() { return m_us; }` (int return of an `unsigned short` member; a `short` return skips the xor) |
| `movsx eax,WORD PTR [ecx+off]; ret` | `int Get() { return m_s; }` (`short` member) |
| `fld DWORD PTR [ecx+off]; ret` | `float Get() { return m_f; }` |
| `mov ecx,[ecx+off]; jmp 0xTARGET` | `void Forward() { m_p->Forward(); }` with the inner method left **undefined** (mapped via symbols.json); defining it lets VC6 inline it and delete the load |
| `mov eax,[ecx]; jmp [eax+0x1c]` | call the 7th `virtual` slot as the last statement: `void Forward() { S7(); }` |
| `mov ecx,IMM; jmp 0xCTOR` | `void Init() { ((Inner*)IMM)->Ctor(); }` (global's dynamic initialiser) |
| `fld QWORD [A]; fcos; fadd st(0),st; fdivr DWORD [B]; fstp DWORD [G]` | `#include <math.h>` + `#pragma intrinsic(cos)`, then `G = (float)(B / (2.0f * (float)cos(A)));` |

Two shapes resist reproduction so far and are skipped by the generator:
`and al,imm` masks (`mov eax,[ecx+off]; and al,1`) and `and [mem],0`
zero-stores — no C++ spelling tried produces those encodings.


## Where the null test sits around a free

`if (p) { free(p); p = 0; }` jumps past the store; `if (p) free(p); p = 0;`
jumps to it. The two differ only in the `je` target (2 bytes in a loop over
two slots), and one function can use both forms.

## A loop in an inline helper or in the method

An inline helper that takes `pFrom`'s array as an extra argument can swap
the registers of `this` and `pFrom` across the whole function. If a diff is
only that swap, write that loop directly in the method (Armor::Copy,
0x004a0bf0).

## Loops over the wearable records' parts

Armor and clothing resolve and save their seven parts with the strength-reduced
pointer on the male slot. That came out only with the loop written in the
method; every inline-helper form pointed it at the female slot or changed the
size. Their loaders keep a part pointer that is set after the first
`GetNextSubrecord`, which needed `if (iTag) { T* p = ...; do {...} while
(iTag); }` rather than `while (iTag)`.

## A local for the data pointer before a lookup

`p = g_pDataHandler->m_pNonDynamicData->FindRace(id)` loads the argument
before dereferencing the handler in one order; the original's order (handler,
argument, dereference, push) came from
`NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData; pData->FindRace(id)`.
The same local is needed when an argument is a virtual call: it keeps the data
pointer loaded across the call.

## Pairs copied in a loop

A strength-reduced loop that copies two-field entries keeps a second source
pointer for the second field only when both fields are assigned one by one in
the method (Race::CopyFrom, 0x004a7d40). A `float` field copied with `fld` and
`fstp` rather than `mov` went through an inline helper taking `float` by value.

## Loaders: sizes and running indexes

`calloc(1, size + 1)` for a chunk-sized string takes a different register
unless the size is first put in a local (Skill load, 0x004a8870). A loader
that fills the next array element per chunk is `Read(a[i++], n)`: the index is
advanced before the call, so the call can be shared with other cases. A
separate pointer bumped afterwards stops that (Faction load, 0x004aceb0).

## A test whose two branches are the same

`al` tested just before a call, with no branch after it, is an `if`/`else` (or
`?:`) with identical arms that VC6 merged (Inventory removal loops,
0x00497ad0).

## Early returns past a local with a destructor

When two failure paths each destroy a stack object and return, VC6 can merge
them in the first such function of a file and keep them apart in later ones. If
the original keeps both, define the function after other code in its class file.

In the same functions (`ReadDescription`), passing a member to a call through a
one-line `static inline` helper chose the original's register where passing it
directly did not.

## A struct argument copied one member at a time

`sub esp,N; mov eax,esp` followed by alternating loads and stores through `eax`
is a by-value parameter whose type has a copy or converting constructor
(`Cell::GetAmbientColor`, 0x004e2030). A plain struct copies through a second
pointer register instead.

## A value stored to the stack as it is pushed

`mov eax,edx; push eax; mov [esp+8],edx` came from passing a value through an
inline getter (`GetFloatValue()`) where reading the member directly pushes it
once (`Cell::GetFogDensity`, 0x004e2280).

## Leaving a loop from inside a switch

When a loop ends `jne top; jmp past` and a `goto` out of the switch gives
`je past; jmp top`, try a `bool bDone` set by the case and tested in the loop
condition. VC6 removes the flag and keeps the original layout
(`Cell::LoadWaterLevel`, 0x004e0990).

## Failures that share the last test's body

When every early rejection jumps to the `result = false` of the function's last
test, a `goto` to a label inside that `if` reproduces it. The result variable
is declared at the top and set to `true` only after the rejections
(`Cell::ShouldSaveReference`, 0x004e12f0).

## Copying a point: initialise or assign

`NiPoint3 p = other;` took the source's address first; declaring `p` and
assigning on the next line loads the three members straight from the object
(`Cell::CreateLootBag`, 0x004ddc70).

## Setters that must share a file with their helper

A method that opens with inlined stores before its first real call usually
inlines a small sibling (a `Reset()`), so it belongs in the sibling's file.
Written elsewhere it calls the sibling and every register after that moves
(InventoryTile::SetFromStack, 0x006313e0).

## Comparison call order through an inline helper

When the original makes the two calls of a comparison in the other order, put
the comparison in an inline helper and pick its parameter order:

```cpp
static inline bool IsKindAfter(Tile* pOther, BaseObject* pObject) {
    return pObject->type > pOther->type;
}
```

## One test for two flag bits

`if ((f & 1) || (f & 0x10)) return true; return false;` gives
`test byte, 0x11; jne`. `return (f & 0x11) != 0;` gives `setne`.

## A null test on the address of a member

A four-byte shortfall in a list walk can be a test of the list pointer, even
though the list is a member and the pointer cannot be null:

```cpp
IteratedList* pList = &m_kEquipment;
if (pList) {
    for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) ...
}
```

## A local for a type field used by an inlined method

`int iType = pAttachment->m_iType;` before a search can be what makes the
inlined copies of a method match, even when the out-of-line copy is
unaffected (Reference::RemoveAttachment).

## A two-value test through an inline bool helper

When the first branch's body should stay next to the test instead of being
merged with a later identical return, wrap the test:

```cpp
static inline bool IsDyingState(unsigned char ucState) {
    return ucState == 19 || ucState == 18;
}
```

A `switch` on the two values gives a range test (`jb`/`ja`) instead
(MobilePlayer::GetActiveAnimationData, 0x00568740).

## Setting or clearing bits from a bool

`flags = b ? flags | mask : flags & ~mask;` loads the field into the register
it stores from in both arms. `if (b) flags |= mask; else flags &= ~mask;` is
two bytes longer.

## A float built up in one variable

If two stack slots are swapped between a base value and a factor, load the
base into the result variable and add to it:

```cpp
float fCost = GetSetting(BASE);
float fLoad = GetLoad();
fCost += GetSetting(MULT) * fLoad;
```

The same applies when two stack slots are swapped with the base read from a
call: initialise the result with that call and add the product to it, with no
separate variable for the base (`MobileNPC::CalculateWalkSpeed`, 0x00526f70).

## A search whose found path is out of line

`goto found;` from the inner loop, with the not-found statements falling out
of it, puts the move after the loop's exit and leaves no second test of the
index (AIPlanner::CompactPackages, 0x00564cb0).

## Delaying a store past a neighbouring one

`unsigned int uiFlags = p->m_uiFlags & ~mask;`, then the other field's store,
then `p->m_uiFlags = uiFlags;` reproduces a read-modify-write split around it.

## A pointer chain that lands in the wrong registers

Hold the middle of the chain in a local of the member's own class before the
next statement or local that needs it:

```cpp
PhysicalObject* pBase = m_pReference->m_pBaseObject;
NiPoint3 kMax;
m_fHeight = pBase->GetBoundingBoxMax(&kMax)->z;
```

The order of the two locals matters. The same local fixed a swapped esi/edi in
MobManager::RemoveMob (0x005637f0) and the load order in
ProcessManager::CreatePlayer (0x0056eae0, `NonDynamicData*`).

## The same member read twice in one inlined body

If an inlined copy of a loop schedules a second read of a member differently
from the original, give each read its own local
(ProjectileManager's destructor, 0x00574f80):

```cpp
Reference* pReference = pProjectile->m_pReference;
pMobManager->RemoveMob(pReference);
Reference* pStillThere = pProjectile->m_pReference;
if (!pMobManager->ContainsCollider(pStillThere->m_spSceneNode)) { ... }
```

## A store that must come before the vtable load

`p->m_bDone = true; p->VirtualCall();` loads the vtable first. Writing the flag
through the array slot while calling through the local keeps the store first
(AIPlanner::RemoveCurrentPackage, 0x00564c50).

## A destructor whose base class stores come after the cleanup

If the original inlines the base destructor but writes the base vtable after the
cleanup code, the cleanup is also written in the derived destructor body, through
a shared inline member (AIPackage::Release). VC6 then drops the base class's
second copy as dead.

```cpp
AIPackage::~AIPackage() { m_bDone = true; Release(); m_iPackageType = -1; }
AIPackageTravel::~AIPackageTravel() { Finalize(); Release(); }
```

If instead an `operator delete` in the cleanup leaves an extra exception state
store, include `<new>` so it is declared `throw()`.

## A member read again after every call

An inline helper that takes the owning object, not the member pointer, makes
VC6 reload the member after each call (the AIPackage `Finalize` overrides).

## A double product compared against a float in memory

`fcomp DWORD PTR [local]` after `fmul QWORD PTR` comes from casting the product
back to float. Without the cast VC6 keeps the float local on the FPU stack and
compares with `fcompp`.

```cpp
float fHour = pHour->GetFloatValue();
if ((float)(m_iHourOfDay * 0.01) == fHour) m_bDone = true;
```

## A struct result with no temporary, then passed by value

`T x = f();` on a returned struct can build it in a temporary and copy it into
`x`. When the caller's frame holds only one copy, declare the callee with an
explicit result pointer it returns (`T* f(T* pResult)`, ending
`*pResult = kLocal; return pResult;`). The callee's code is the same.

## Member-by-member copies against dword copies

A struct copied field by field in one place and as whole dwords (passing it by
value) in another has no `operator=` or copy constructor: the field copy is an
ordinary member function (`CombatSession`, `ActiveMagicEffect::CopyFrom`).

## The order of a floating-point sum

VC6 reorders the terms of one sum expression, whatever order they are written
in. To fix the order of the additions, build the sum up a statement at a time:

```cpp
float fSum = fZ * fZ;
fSum += fX * fX;
fSum += fY * fY;
return (float)sqrt(fSum);
```

## Two reads through a pointer that may be null

When the original tests `m_pReference` and reads the base object twice, once per
use, call an inline accessor written with an early return each time. A
conditional expression (`p ? p->base : 0`) gives different code.

```cpp
static inline Actor* ActorOf(MobileActor* pMobile) {
    if (!pMobile->m_pReference) return 0;
    return (Actor*)pMobile->m_pReference->m_pBaseObject;
}
```

## Adding a global float to a member

When the original loads the global pointer and its float before the `this`
member it is added to, read the float into a local first. Writing
`p->m_fTimer += g_pWorld->m_fDelta;` loads the member's pointer first.

```cpp
float fDeltaTime = g_pWorldController->m_fDeltaTime;
m_pMobileActor->m_kActionData.m_fSwingTimer += fDeltaTime;
```

## A struct result that is not copied

When a function hands its callee's struct result straight back (one `call`, no
temporary, `eax` left as the callee set it), declare both with an explicit
result pointer: `NiPoint3* Get(NiPoint3* pResult)`. Returning the struct by
value builds a temporary and copies it.

If the original instead ends with `mov eax,esi` after the call, the function
returns its own pointer: `Call(pResult); return pResult;`. For an operator,
declare a second method at the operator's address that takes the result
pointer (`NiMatrix3::Multiply`).

## A pointer loaded before a call in a comparison

When the original loads a pointer into a saved register, then calls, then
compares the result against memory through it, the memory operand was written
first: `p->m_pRef->z > pCell->GetWaterLevel()`. Written the other way round the
pointer is loaded after the call.

## A local pointer to an embedded member

Two inline methods called on `m_kMember` can reload its fields where the
original keeps them in registers. `T* p = &m_kMember;` and calling through `p`
makes VC6 compute the address once and carry a field from the first inlined
body into the second.

## Swapped saved registers after early returns

If two saved registers are exchanged (say a parameter and a result that starts
at zero), move the result's declaration down past the early returns, to just
before the code that first needs it.

## std::list methods come out whole from an explicit instantiation

A run of small functions that unlink nodes, `operator new` a fixed node size and
copy an element is `std::list<T>`. The node size is `sizeof(T) + 8`. Model `T`
(its copy constructor and destructor decide most of the bodies), then
`template class std::list<T>;` in its own file emits every method to compare.
Declare `operator==`, `!=`, `<` and `>` on `T` so the whole class instantiates.

VC6 emits nothing for an explicit instantiation of a single member
(`template void std::list<T>::clear();`), and the whole-class form needs every
comparison operator on `T`. For an element type you cannot add them to, the
members only appear once real code calls them.

## Comparison operators decide whether list::merge and sort inline their test

An undefined `operator<` leaves `merge`/`sort` calling it. Define the operators
inline on the element (here on the key at +0x1C) and the comparison is a single
`cmp`. A `_Xran` body that references its message string will pass the masked
byte compare but fail the full build's relocation check, so leave it out until
the string is modelled.

## One explicit instantiation brings its helpers along

`template class std::vector<unsigned int>;` also emits `_Ucopy`, `_Destroy`,
`size` and the free function `_Construct(unsigned*, const unsigned&)`, each of
which the game has once and shares between every vector of four-byte
elements. They can be registered like the members. `#pragma auto_inline(off)`
did not make `list::erase` stay out of line (PathSearch::EraseLists, still
not matching).

## Probing instantiations finds shared container bodies

Compile `template class std::deque<int>;` (or any container and element type)
alone, run every function in the object against the unmatched originals with
relocations masked, and register what hits. The game's bodies are shared
between element types of the same size, so one instantiation is enough.
`deque<int>` and `map<string,int>` gave fourteen this way.

## Containers of plain structs need all four comparison operators

`template class std::vector<T>;` and `std::list<T>`/`std::deque<T>` fail to
compile for a struct unless it defines `==`, `!=`, `<` and `>` (the container
comparison templates are instantiated with it). Stub them returning false;
the bodies are never compared. One stand-in per element size is enough for
the sizes 8, 12 and 16; the game's vector bodies are shared between types.

## std::map and std::set code in the game takes no lock

The game's `_Tree` functions (rotate, `_Min`, `_Lbound`, iterator `_Inc`/`_Dec`)
contain no `_Lockit` calls, while our `/MD` build emits them. Put `#undef _MT`
as the first line of the source, before any include, and the bodies match.
Instantiate the tree base explicitly as well as the map:
`template class std::_Tree<K, std::pair<const K, V>, std::map<K, V>::_Kfn,
std::less<K>, std::allocator<V> >;`. The `_Nil` global in each body is a
per-type static, so it must be named in symbols.json at the address the
original uses; one name can only point at one address, so a body whose
original copy refers to a different `_Nil` of the same type cannot be
registered.

Finding which original copy belongs to which map type: the matcher gives several
candidate addresses per function with the same masked bytes; read the `_Nil`
dword out of each original copy. Copies sharing a value belong to one type, and
the order the statics were laid out (descending addresses for declaration order)
says which member of the class it is. Types whose maps sit next to each other
in a class have adjacent `_Nil` globals (0x7c7c7c, 0x7c7c84, 0x7c7c8c here).

## Event handlers: read the argument count off the stack offsets

UI callbacks usually take `(Element* pOwner, int iEvent, int iData0, int
iData1, Element* pSource)`, but a handler often reads only some of them, and
the unused ones show up only as stack offsets. If the original reads
`[esp+0x28]` where your one-argument version reads `[esp+0x18]`, the function
has more parameters; count the offsets (`+4` first argument, `+8` second, ...)
and declare all of them, even unused ones. A condition on `[esp+0xc]` is on the
third argument, and a forwarded call pushes arguments last-to-first, so
`push a5; push a4; push 0x20; push a2; push a1` is `f(a1, a2, 0x20, a4, a5)`.

## A key built after the menu lookup

`FindMenu(id)` followed by a call that also takes the id as a `PropertyKey`
argument compiles in the original's order only when the lookup is its own
statement first: `Element* pMenu = UI_FindMenu(id); PropertyKey kKey;
kKey.m_id = id; f(a, kKey, c, d, pMenu);`. Written as one expression the key is
built first and every register after it shifts. A key loaded as a whole dword
from the global (`mov ecx,[id]`) is `*(PropertyKey*)&g_id`.

## Yes/no message boxes

The prompt is `UI_ShowQuestionBox(GetGameSettingValue(text), ...(0x44 yes),
...(0x45 no), 0)` with the settings nested in the call (they are evaluated last
to first, so the 4th argument is pushed first), followed by a separate
`Element* pMessage = UI_FindMenu(g_idMenuMessage); pMessage->SetProperty(
g_idMenuMessage_on_result, (int)&Handler, 0x20);` statement.

## A dword key and a result in the wrong register

When the original loads a property id as a whole dword (`mov ecx,[g_id]`
pushed straight) and the matcher differs only in which register holds the
result pointer (`lea ecx` vs `lea edx`, or `mov eax,[eax]` vs `mov ecx,[eax]`),
copy the key to a local first: `PropertyKey kKey = *(PropertyKey*)&g_id;`
and, for a value that is passed on, read it into an `int` local. Whether the
null check is `if (!p) return 0;` first or `if (p) { return ...; } return 0;`
decides the branch polarity; read the original's `je`/`jne` to pick.

## Chained calls evaluate the last argument first

`pMenu->FindChild(idIcon)->SetFlag57F2(iFlag)` loads `iFlag` before it calls
`FindChild`; the original loaded the child id, called, then loaded the flag.
Split the chain into `Element* pIcon = pMenu->FindChild(idIcon);
pIcon->SetFlag57F2(iFlag);` to get the original's order. The same applies to
any `f(a)->g(b)` where the original reads `b` after the first call.

The reverse happens with a virtual call in the first argument:
`RemoveSound(pStack->m_pObject->GetSound(), GetMobilePlayer()->m_pReference)`
loads `pStack->m_pObject` before calling `GetMobilePlayer`, where the
original calls first. A static inline helper that takes the second value as
a parameter (`StopLightSound(pStack, GetMobilePlayer()->m_pReference)`)
evaluates the argument first and gives the original's order.

## A merged tail call

When the original ends both branches of an `if`/`else` with the same call
and its own `ret` each (`call f; pop ecx; ret` twice), write the call once
after the `if`/`else`; an early `return` in the first branch produces the
wrong cleanup (`add esp,4` instead of `pop ecx`).

## Counting non-null results

`edi = 0; if (a) edi = 1; if (b) edi++; if (c) edi++` is three independent
tests, not a nest: the original's `je` targets jump to the next test, not to
the end.

## Three stores of one value go through an inline `Set(x, y, z)`

A function that writes `-x, -y, -z` (or `x*k, y*k, z*k`) to an out pointer
and returns it loads z, y, x onto the FPU stack and stores x, y, z. Direct
member stores load in store order, and returning a struct builds a temporary.
Give the vector an inline `void Set(float fX, float fY, float fZ)` and call
`pResult->Set(-x, -y, -z)`: the arguments are evaluated last to first.

## A branch between two values can be one ternary

`if (ucRaw == 1) return a; return a * m / 250;` and the same through locals
all compile with the master volume loaded before the setting. The single
expression `return ucRaw == 1 ? a : a * m / 250;` loads the setting first and
matches. When only the register order of two loads differs, try the ternary.

## A byte test read from a dword

`return ((~flags) >> 3) & 1;` is done on eax, and `unsigned char` locals load
the byte (`mov al,[ecx+0x34]`). The original loads the dword and then does
not/shift/and on `al`: read the dword into an `unsigned int` local, then
`bool b = (unsigned char)(~uiFlags) >> 3 & 1; return b;`.

## A division by a constant that is not 1000

`imul` by a magic number followed by `sar edx,N` is `/ (2^(32+N) / magic)`;
the value is not always 1000. `0x10624dd3` with `sar edx,4` is `/ 250`, with
`sar edx,6` it is `/ 1000`. Divide by the number you compute, not the one you
expect.

## A `je` to the end of the function is not always a return

If a function's last `jne`/`je` target lies past its own final `ret` (a shared
`xor eax,eax; ret` that belongs to the next function), no compiled
`switch`/`if` reproduces it: the compiler gives each function its own tail.
Mark it `// NOT MATCHING YET` instead of trying more forms.

## A function that returns a full int

`mov eax,1` / `xor eax,eax` before the `ret` (not `mov al,1`) means the return
type is `int`, not `bool`, even when the function only returns 0 or 1.

## A two-case switch with one body needs a `goto`

`sub edx,0; je L; dec edx; jne Done; L: ...` is `switch (x) { case 0: ...; case 1: ... }`
where both cases run the same code. `case 0: case 1:` instead gives a range
check (`test; jl; cmp; jg`). Write `case 0: goto Body; case 1: Body: ...` to get
the original's two compares.

## A flag re-read after a store is `volatile`

If the original reads a thread flag again straight after storing another
byte of the same object (`mov [this+0xB50E],1; mov al,[this+0xB511]; test al,al`),
VC6 drops the second read for a plain `bool`. Declare the flag `volatile bool`
and the test, the loop's top test and the call-argument order then follow the
original. A call with two argument forms (`push 4; jmp L; push eax; L: call`)
is an `if`/`else` with one `Sleep` call in each branch, not a ternary.

## A search that repeats itself is "found" and "not found" blocks joined by `goto`

When the original scans a buffer, then scans it again from the start on a hit
(`je Found` out of the first loop, a second identical loop at `Found`), write
the first loop with `if (... == x) goto Found;` and the not-found work after
it. A `break` plus an `i < N` test costs an extra compare and jump each. Declare
the loop variables above the first `goto`, since a jump may not skip an
initialisation. An unsigned countdown wants `i != 0` (a `test`/`je`), not
`i > 0` (which gives `jbe`).

## UI event handlers: the element is often the fifth parameter

A `bool` handler that reads a property of "the clicked element" and ignores its
other arguments takes `(int, int, int, int, Element*)`. If the stack offsets
read `[esp+0x28]` where yours read `[esp+0x18]`, the element is further along
than you think. A property setter whose value arrives in a register
(`mov eax,2; push eax; ... call SetProperty`) is the `PropertyValue` overload
with a local `PropertyValue` holding the integer, not the plain `int` overload.
When a `FindChild` result feeds a later call whose arguments are pushed first,
put the `FindChild` in its own local so it is evaluated before them.

## A body inlined into one caller is an out-of-line method plus a static inline copy

When a function (`IsExteriorGridInMemory`) is called elsewhere and also appears
inline inside a sibling (`IsCellInMemory`), write the body twice: the method,
and a `static inline` helper used by the sibling. A tail `return a < b;` that
adds an unwanted `xor eax,eax` before the compare is fixed by
`bool bIn = a < b; return bIn;`.

## Read a second property key into a local, and look for the fifth parameter

When the original loads a second `GetProperty` key with a plain `mov eax,[g]`
and your inline `*(PropertyKey*)&g_id` argument comes out through `ecx`, copy it
into its own `PropertyKey` local first (`PropertyKey kKey = *(PropertyKey*)&g_id;`).
For a UI handler whose argument reload comes "from the stack after the lookup"
(`mov ecx,[esp+0x18]` after a call), the compared value is the fifth parameter,
not the first.

A property's pointer value compared with a parameter: take it into an `Element*`
local first (`Element* pBound = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
if (pTarget == pBound)`). Comparing against `kValue.m_pPointer` (or a `PropertyValue`
local) keeps the parameter load after the call and comes out one byte longer
(0x0060ba40, 0x0060bad0). Other recurring shapes: a `bool` argument that the original
builds with `jne; push 1; jmp; push 0` is an `int` parameter (`SetFlag57F2(cond ? 1 : 0)`,
not `SetVisible`); a two-id handler `(int, short)` reads its short from `[esp+0x14]`
after three pushes.

More UI-handler shapes (this cycle): a handler that forwards all of its arguments
unchanged to a callee takes the same five parameters (`(Element*, int, int, int, Element*)`);
an id passed as a signed `short` is a `movsx` where an unsigned `UI_ID` is `xor`+`mov`, so
cast `(short)g_id` to get it; a `PropertyValue` zero or constant kept in a register needs
one local per call; to keep a call's argument loads after an earlier child lookup, split the
chain into locals (`Element* pPlain = ...; int iX = x; ...`); a loop that reloads
`begin()` each pass is `for (p = end(); p != x->m_vChildren.begin(); --p)`; x87 float copies
between fields go through a `static inline void CopyFloat(float&, float)` helper; a delta
that the original applies unconditionally but guards only the flag for is
`if (a != b) flag = true; field += b - a;`. Two shapes that did not yield: an early
`return` in the middle of a function that saves registers only after the return
(shrink-wrap spill, 0x005fdfa0, 0x005b24d0) and a stack copy of a pointer before `delete`
(0x0058e0b0).

Tree walks and call shapes (UI): a forward walk over `m_vChildren` caches `end()` in a local
before the loop (`pp = begin(); ppEnd = end(); for (; pp != ppEnd; ++pp)`), while the backward
walk re-reads `begin()` in the condition; `GetProperty` called on a child as
`(*pp)->GetProperty(k, 0x20, (int)*pp, 0)` loads `ecx` before the pushes; when the original
jumps over a call that sits in the fall-through path, that call is the `else` branch of the
inner `if`, not a statement after it; a string formatted with `sprintf` and then passed to a
`Get58(id)->SetText(buf)` chain needs the lookup in its own local. Not matched: passing a
12-byte struct by value (the original keeps an unused 12-byte local, 0x005d2560/0x005d25b0),
and a call with one more argument than its header declares (0x005fe070).

## Counted references (`NiPointer`) in small helpers

- A getter that returns a `NiPointer<T>` by value (hidden result pointer, `ret 4`, `inc [obj+4]`) matches as
  `return NiPointer<T>(m_sp.m_pObject);`. `return m_sp;` copies bitwise, because `NiPointer` has no copy
  constructor, and the increment is lost.
- A copy-constructor-shaped function (`mov eax,ecx; ... inc [edx+4]; ret 4`) is `m_sp(rOther.m_sp.m_pObject)`.
- `NiPointer::operator=(T*)` matches as `return m_sp = p;` (the original returns `this`, which is the member).
- `operator=(const NiPointer&)` re-reads the source pointer after releasing the old one; write the compare,
  release, copy and acquire out by hand instead of using the header's `operator=`.
- Return the `const` char/short compare forms the way the original encodes them: `cmp cx,0xffff` is
  `(unsigned short)v == 0xFFFF` (a `-1` compare would use the shorter sign-extended encoding).
- `ret N` on a free function that is not a member means `__stdcall`.
- A vector-by-scalar helper that loads the source in reverse order is a call through a three-argument
  helper (`SetXYZ(out, s*in[0], s*in[1], s*in[2])`); the arguments are evaluated right to left.
- `return a_in_range ? ptr : 0` and `if (!in_range) return 0; ...` compile differently; the original's
  `jae` to a shared `xor eax,eax` needs the in-range case written first.

## Self tail call kept as a jump

A method that recurses on another object (`m_pParent->Get()`) and ends in
`jmp` to its own first instruction, reloading `this` from the parent, needs the
recursion as one arm of a ternary:
`return (m_pParent && m_iValue == INHERIT) ? m_pParent->Get() : m_iValue;`.
Written with `if (...) return m_pParent->Get();` VC6 turns it into a loop that
differs by a few bytes.

## Tree `_Erase` without an unwind frame

With `_MT` undefined, `std::_Tree::_Erase` still gets an exception frame under
`/GX`: `_Lockit`'s empty destructor is live across the recursive call. The
game's copies have none, so their file is built without `/GX`
(`flags` in its `build/units.json` entry).

## A list unlink as its own inline function

When a method unlinks a node and then deletes it, and the registers of the
node and its key come out swapped (or the callers that inline it save a
register on entry instead of only on the found path), put the unlink in a
`static inline` function taking the head by reference, and keep the `delete`
in the method. `Reference::RemoveAttachment` and the functions that inline it
needed this.

## Two branches that each keep their own return

When both arms of an if/else do the same compare and `return 1`, VC6 shares the
`fcomp` and the return. If the original keeps two full copies, put the logic in
an inline helper that returns early from the first arm (`if (a > b) { if (...)
return 1; return 0; }`), and return the helper's result (`NearlyEqual`,
0x005547e0).

## An int that visits the stack before fild

`mov [esp+n],eax; fild [esp+n]` for a value that was just read through a
pointer (and a frame one slot larger than yours) is an inline conversion
helper, `static inline float F(int i) { return i * 0.01f; }`, called with the
read as its argument. Written in place, VC6 loads it with `fild [eax]`
(UI_PrefsAISlider, 0x00602170).

A branch that lands a few bytes early or late after an `if (!pMenu)` block can
mean a following call belongs inside the block (UI_ShowLoadingMenu, whose float
argument is also copied as a dword).

## A constant property value: `mov eax,n; push eax`

`SetProperty(id, n, type)` pushes a constant directly. `mov eax,n; push eax`
(or `mov ecx`) before the id means the value went through a `PropertyValue`,
usually inside an inline setter:
`PropertyValue kValue; kValue.m_iInteger = n; e->SetProperty(id, kValue, type);`
The same setter taking a float explains `mov [esp+n],imm; mov edx,[esp+n]`.

## A property key loaded through eax: name the key

`GetProperty(*(PropertyKey*)&g_id, ...)` can load the id into edx or ecx (6 bytes)
where the original has `mov eax,ds:g_id` (5 bytes), leaving the function one byte
long with otherwise identical code. Declaring `PropertyKey kKey = *(PropertyKey*)&g_id;`
and passing `kKey` gives the eax load. When a function reads the same property
twice, reuse the one local and assign it again before the second read.

## An inherited size is asked of the parent

The inline width and height getters test `m_pParent && m_iWidth == 0xFFFF80CD`
and then call the out-of-line inherited getter **on the parent**
(`m_pParent->GetInheritedWidth()`), so ecx holds `+0x28`. Calling it on the
element itself compiles two bytes longer.

## A member address through `lea`: pass the object to an inline helper

`p->m_pBaseObject->m_kObjectType.Get()` compiles to `mov ecx,[..+0x28]; add ecx,4`.
Where the original has `mov eax,[..+0x28]; lea ecx,[eax+4]`, pass the object to
an inline helper that takes the address itself, such as
`inline int ObjectType(BaseObject* p) { return p->m_kObjectType.Get(); }`
(Disintegrate Weapon, Lock). A helper that looks the object up itself, or a
local inside it, still gives the `add` form.

## A lookup helper moves calls ahead of the other arguments

With `inline MobileActor* Target(MagicEffectInstance* p)` returning
`(MobileActor*)p->m_pTarget->GetAttachedMobileObject()`, VC6 makes that call
before it evaluates the call's other arguments. Where the original pushes an
argument first, or works out a value before the lookup, write the lookup out in
place: `((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->...`
(Chameleon's opacity, Disintegrate Weapon's UnequipItem). The same applies to a
member read in a switch: `ActionData& kAction = <direct lookup>->m_kActionData;`
keeps the two offsets apart (`add eax,0xcc` and then `+0x11`), where the lookup
through the helper folds them into one (Invisibility).

## A map find called out of line

The game has out-of-line copies of `_Tree::find` with `_Lbound` folded in
(0x004571e0, 0x00456290), where an ordinary `map::find` inlines and calls
`_Lbound`. Two things produce the call:

- The container is a `std::multimap`: its find stays out of line where the
  map's inlines. `MagicInstanceController::m_mapReferenceToSerial` is one
  (a reference can have several casts), and its callers walk every entry with
  the key.
- More inline sites after the find shrink its share of the budget (see "The
  inlining budget"). In `RetireMagicCastedByActor` (0x00454ec0) an inline
  `GetStateBlock()` getter after the lookup pushed the serial map's find out of
  line; with the plain field read, find inlined and called `lower_bound`. A
  loop whose condition the original repeats (once before the loop, once at its
  end) has two finds: the first gets the smaller share and is the one called.

## A character spilled just before the glyph lookup

When the original stores a character to the stack only right before a
table lookup (`cmp al,0x80; mov [esp+x],al; jb ...`), don't keep it in a named
local from the top of the loop. Read `pcText[i]` in each earlier test and take
the copy at the lookup: `unsigned char c = pcText[i]; if (c >= 0x80) c =
g_aucFontCharMap[c];` (`Font::WrapTextInPlace`, 0x0040bbc0). A named local
read once at the top is stored at once.

## Comparison operands through a two-argument helper

`a == b` evaluates `a` first. Where the original calls the target's lookup
before `GetMobilePlayer()` but then compares `cmp eax,esi` (player in eax),
neither plain order matches. Pass both through
`inline bool Same(MobileObject* pPlayer, MobileObject* pMobile) { return pMobile == pPlayer; }`
called as `Same(GetMobilePlayer(), pRef->GetAttachedMobileObject())`: the
arguments are evaluated right to left, and the body fixes the compare order
(`TriggerSpellBoundArmorEvent`, 0x00466270).

## Small signature facts

- A member function that never reads `ecx` is `static`; otherwise callers set
  up `this` for nothing (`Element::AllocateChild`).
- A byte parameter the callee only passes on is `unsigned char`: an `int`
  makes the caller zero-extend it with `and edx,0xff` (`CallHandler5D`).
- A flag compared as a whole dword (`cmp [esp+x],eax`) is an `int`, not a
  `bool` (`TriggerCommandEvent`'s actor type).
- A bit test written `test byte [eax+0xd8],2` comes from an inline `bool`
  getter (`Race::GetBeast`); the open shift `(m_uiFlags >> 1) & 1` gives
  `shr`/`test al,1`.
- A clamp that the original writes as a conditional move-like branch can need
  the ternary `m = w > Max() ? Max() : w`, where an `if` does not match
  (`Element::CreateImage`).

## An unsigned short id passed as a `Property`

`GetProperty((int)(unsigned short)g_id, ...)` loads the id as a dword and masks it
(`mov eax,ds:g_id; and eax,0xffff`). When the original zero-extends a word
(`xor eax,eax; mov ax,ds:g_id`), call the `Element::GetProperty(Property, ...)`
overload (`Property` is a `short`) with `(Property)(unsigned short)g_id`
(`UI_ContentsTileClicked`, `UI_AlchemyAddIngredient`). Literal ids such as
`0xFFFF802C` are then ambiguous between the overloads: cast them to `int`.

## An out-of-line copy of a function inlined in its own file

When a function is inlined into callers in its own file and the original also
has a standalone copy, define it without `inline`. /Ob2 still inlines it at
the callers in that file and emits the copy as well
(`Reference::RemoveLightAttachment`). Check with `find_matches.py` first:
the other `inline` removers in `reference.cpp` have no standalone copies.

## A two-sided compare as one ternary condition

`if (!(f > 0 ? f < c : -f < c)) return;` keeps the original's shape, with the
positive arm's failed test returning on its own (`pop`/`ret`) and the negative
arm (`fchs`) jumping to the shared exit. Nested `if`/`else` returns merge both
exits, and a ternary absolute value `(f > 0 ? f : -f) >= c` makes one compare
(`Reference::AddCollideeToGroup`).

## Copying a point: whole-struct assignment vs fields

Assigning a point as a whole (`m_kPosition = kStart.AsPoint();`) stores x, y,
z in order. Field-by-field assignments from the same local schedule the stores
differently. The reverse case also happens: a temporary copied field by field
(`m_kOrientation.x = kTmp.x; ...`) gives the `fld`/`fstp` first field and the
spilled y and z of the original (`ReturnToStartCell`).

## Read the member again for each virtual call

When the original reloads `[edi+0x28]` (a member pointer) before each of
several virtual calls, write the member expression at each call
(`m_pBaseObject->GetSound()` three times). A helper taking the pointer as a
parameter caches it in a register. Writing the code out at each site matches;
a macro also matches but reads worse (`Reference::AttachDynamicLightToCell`).

## A member re-read in each switch case

If the original reads a member again inside every case of an inlined switch
(`mov edi,[ebx+0xac]; add edi,0x40` in one case, `mov ecx,[ebx+0xac]` before
the call in another), pass the owner to the helper and read the member in
each case:

```cpp
static inline ReferenceList* GetInteriorReferenceList(DataHandler* pHandler, int iList) {
    switch (iList) {
    case 0: return &pHandler->m_pCurrentInteriorCell->m_kPersistentRefs;
    ...
```

Passing `m_pCurrentInteriorCell` as an argument loads it once before the
switch, and every register after that moves. A path that holds the cell in a
local (the exterior one) keeps the `Cell*` helper
(`DataHandler::UpdateLightingForReference`).

## An argument evaluated before the object

`Target(pInstance)->Method(iDelta)` through an inline helper fetches the
object first and then reloads `iDelta` (its address was taken earlier). The
original pushes `iDelta` from its register before the
`GetAttachedMobileObject` call: write the object expression out
(`((MobileNPC*)pInstance->m_pTarget->GetAttachedMobileObject())->...`)
(`SpellEffectCharm`).

## Operand order decides `cmp` and the register of a sum

`i < m_uiSize` compiles to `cmp ebp,eax; jae`; the original's
`cmp eax,ebp; jbe` comes from `m_uiSize > i` (`SetNodeAlpha`). In the same way,
`a + b` loads `a` first: `g_uiInteriorCellBufferSize + g_uiExteriorCellBufferSize`
gives `mov eax,[ext]; add eax,ecx`, the other order a `lea`
(`DataHandler::RemoveFromAllTargetLists`).

## A loop that tests its count at the top and its node at the bottom

`cmp ebp,7; jge exit` at the top and `GetNext(); test; jne top` at the bottom
come from `while (pNode) { if (iCount >= 7) break; ...; pNode = GetNext(); }`
after an early `if (!pNode) return;`. A `do { if (...) break; } while (pNode = GetNext())`
moves the count test to the bottom (`SpellEffectExtraSpell`).

## A flags value computed before a call that comes first in the arguments

`int iFlags = pLight->m_uiObjectFlags | 1;` on its own line puts the `or` before
the second `GetAttachedLightData()` call, as in the original, even though the
callee takes an `unsigned char`. Writing the expression in the argument list
evaluates it after that call, and a byte local stores a byte
(`DataHandler::LightReferenceFrom`).

## A function-local static and its atexit stub

`static Statistic s(...)` inside a function produces a guard byte, the object
and an `_$E<n>` destructor stub. Name the guard and the object in
`build/symbols.json` (`_?$S<n>@?<k>??Func...@4EA` and
`_?s@?<k>??Func...@4VStatistic@@A`, as the tool prints them). The stub is a
file-local symbol, so it resolves only when it is registered in the same unit
(`SpellEffectCharm`, `_$E35`).

## Pass a smart pointer's raw member to avoid a conversion call

Passing an `NiPointer` where a raw pointer is expected (or casting it) can
emit an out-of-line conversion call. `spProperty.m_pObject` passes the raw
pointer with no call, as the original does (`DataHandler::UpdateCollisionBoxes`).

## A null-tested downcast

`if (p) return IsKindOf(p) ? p : 0; return 0;` gives the original's node cast;
the same expression written inline as `p ? (IsKindOf(p) ? p : 0) : 0` matched
too (`UpdateCollisionBoxes`).

## One `return false` after both loops

When an interior and an exterior search loop share one epilogue, write
`if (...) { loop } else { loop } return false;` with the `return true` inside
each loop: separate `return false`s duplicate the epilogue
(`DataHandler::FindCellInLoadingState`).

## Declaration order and if-assignment instead of a ternary

`unsigned int uiTotal = 0;` declared first and `int iCount = 25; if (iMode != 2) iCount = g;`
instead of `iMode != 2 ? g : 25` fixed the instruction order
(`DataHandler::CountRecordsToLoad`).

## Keep the original's redundant null test

Passing the array element `m_ppExteriorCellBuffer[i]` to an inline helper that
tests for null keeps the original's second test; a null-checked local lets VC6
drop it (`DataHandler::UnloadCells`, `ReleaseOldestExteriorCell`).

## Duplicated tail code is a duplicated inline helper

When the original repeats the same block in two branches (interior and
exterior), the source calls one inline helper from both. Lists walked in
different orders need separate selector helpers (`DataHandler::SetupCellReferences`).

## The case label after a `for` needs braces

VC6 leaks a `for` loop variable to the end of the enclosing scope, so a later
`case` label skips its initialisation (C2360). Brace the case body.

## Only earlier-defined functions are inlined

In one file, a function defined *after* its caller is still called out of
line; one defined before is inlined (`UnloadCells` calls the later
`IsExteriorGridInMemory` but inlines `UnloadLoadedExteriorCells`).

## A classifying switch as an inline bool helper

When the original runs a type switch first and then tests a pointer once for
all the matching cases, write the switch as an inline `bool` helper and test
`IsX(...) && pPicks` once. A `switch` whose cases attach directly gives a
different block order and stack slot. Inside the helper, `if (flags & 2) return true; break;`
gives `test byte [..],2`, where `return (flags & 2) != 0` materialises a bool
(`DataHandler::AttachReferenceToCellRoots`).

## Getter call order in a sum

`g_fTimer = g_pWorldController->GetDeltaTime() + g_fTimer;` loads the delta
first (`fld [wc+0x2C]; fadd [timer]`). Writing `g_fTimer += m_fDeltaTime` or
reading the field directly loads the timer first (`UpdateEnvironmentalSounds`).

## A call in the comparison, not a local

`if (TES3_Rand(0) % 100 < GetGameSettingValue(x))` keeps the setting in a
spilled slot and a zero in `ebx`, as the original does; an `int iOdds` local
takes `ebx` (`ActorAnimationController::StartCastAnimation`).

## A file-static global is tested in a scratch register

When the original loads a global, tests the scratch register and only then
copies it (`mov eax,[g]; cmp eax,esi; mov ebp,eax`, or `test ecx,ecx; mov
esi,ecx`), the global is `static` in that file. An `extern` one is loaded
straight into its final register. No local, cast or helper imitates this. Map
the address in the unit's `data` table (`NonDynamicData::ConstructObject`,
`s_pLoadingCell`, `s_pLoadingDialogue`).

## An extra tail copy can be caused by another case

In a very large function VC6 may copy a short `call; return 1` tail in one
`case` because of how a different `case` is written. If a tail is copied and no
rewrite of that case helps, turn `if (x) { ...; return 1; }` into plain
`if`/`else` in the *other* cases. In `ConstructObject` the script record's copy
came from the dialogue info record.

## Clear the pointer after a delete and fall through

`if (p) delete p; p = 0;` followed by `if (p) list->AddTail(p); return 1;`
makes the delete's null jump go to the last `return 1`. An early `return 1`
sends it to a nearer copy (sounds in `ConstructObject`).

## `switch` on a single subrecord tag

A read loop that reloads the file pointer at the end of the body, not at the
top, has a `switch` with one `case` where an `if` compiles to the same compare
(the `GAME` record in `ConstructObject`).

## Split an `||` condition into `if` / `else if`

`if (a && b) p = g; else if (c && d) p = g;` leaves the compared fields in
memory and `this` in its register, where one `||` condition or an inline helper
copies them to registers (the `PGRD` record in `ConstructObject`).

## An inline lookup that tests what it returns

`if (p) { Cell* pCell = (Cell*)p->m_pData; if (pCell) return pCell; } return 0;`
lets the caller drop its own null test. `if (p && p->m_pData) return ...`
matches on its own but leaves a third test in the caller
(`NonDynamicData::GetCellByGrid`).

## The scope of an uninitialised local picks its stack slot

Declaring a scratch variable inside the `if` that fills it lets it share an
earlier slot; declared at the top of the `case` it gets a later one.

## A `return` in a case saves a register only there

When a register is pushed and popped around one `case` and not the whole
function, that case ends in `return` and the switch has `default: return`
(`NonDynamicData::RevertObject`).

## Cases that only `break` still shape the comparisons

The pivots of a compiled `switch` count every listed case, also the ones that
do nothing. If the first compare is not the middle of the known cases, look for
listed types that are ignored (`RevertObject` lists books, spells, enchantments
and potions). The order of the cases decides which tails are merged; with few
cases, try every order (`NonDynamicData::IsBuiltInObject`).

## A shared function-wide variable stops constant folding

After `if (n == 4)` VC6 uses the constant 4 only when `n` is a local that is
assigned once. The same size stored in a variable the whole function reuses
keeps its value, so `memcpy(p, q, n)` stays a `rep movs` instead of one dword
move (`ScriptCompiler::compileFunction`).

## Which stack slot a function-wide variable gets

In a large `switch`, a value kept in a shared variable and the same value kept
in a case local give the same code but a different frame. If two slots are
swapped or one variable is 4 bytes off, list the cases that use each slot and
move single uses between the shared variable and a case local.

## An optional value written error-first

`if (!Parse()) n = 0; else n = atoi(s);` compiles without an `xor eax,eax`,
because eax is already zero on that path. `n = Parse(); if (n) n = atoi(s);`
gives the same instructions, but another register choice for the values around
it; the form with the `else n = 0` last adds a jump and an `xor`.

## An inline search that returns a "not found" value

`return 0xFF` at the end of an inline search, tested by the caller with
`== 0xFF`, leaves two copies of the error block: one after the loop and one
after the compare. An explicit loop needs a second test that the original does
not have.

## Name the pointer passed from a table

`const char* name = table[i].name; stricmp(name, s)` reuses the register of the
index. With the expression written as the argument VC6 takes a new register,
which shifts every scratch register after it.

## The number of exits decides which error copy survives

VC6 merges identical error blocks across cases, but only when their exits agree,
and an extra exit can reverse which copy is kept, even in a distant case. When
everything else matches and one `jne` goes to the wrong copy, change the
`return false` statements, not the block: let the failures of one case leave
through a common exit, then check the other merged blocks again. The block that
holds the shared exit always stays in place. In `compileFunction` three commands
share one `fail` label.

## Step to the parent before the recursive call

`mov edi,[edi+18h]; push edi` before a recursive call, with `edi` unused after
it, is an assignment: `pNode = pNode->m_pParent; r = F(pNode);`. Passing
`pNode->m_pParent` directly loads a scratch register (`GetNodeReference`).

## A constant result that is still kept in memory

A `bool bResult = true` that is stored on the stack and reloaded at the end,
although no other store is visible, is cleared and tested on the way:
`if (!p) bResult = false; if (!bResult) { ...; return false; }`, with another
exit that clears it and uses `break`. VC6 removes those stores but no longer
treats the variable as a constant (`AddMasterFiles`).

## A countdown that ends with `test; ja`

`while (i-- > 0) delete p[i];` with an unsigned counter decrements first and
then tests the old value (`test ebx,ebx; ja`). `for (i = 3; i > 0; i--)` with
`p[i - 1]` ends with a plain `jne` (`PartSet::Destroy`).

## A copied field that goes through a temporary

`int iIndex = pFrom->m_iIndex; m_iIndex = iIndex;` can give the original's
register order where the direct assignment does not (`LandTexture::CopyFrom`).
The reverse also happens: a local for a member that is read twice can cost a
reload (`ContainerInstance::SaveRecordSpecific`). Try both when only scratch
registers differ.

## The function before it in the file

VC6 carries some state over from the function it compiled before. The first
function of a file can come out differently from the same code further down:
`return` blocks are copied for every exit instead of shared, and some register
choices change. If a function's exits are private copies where the original
jumps to one, and nothing in its source changes that, compile it after another
function. Any function will do, but use its real neighbour in the original.
`UI_EquipInventoryTileToPlayer` needs `UI_UpdateInventoryWindowTitle` before it,
and `InventoryData::AddTile` (0x00632fc0) also only matches this way.

## The limit on tracked locals

In a very large function VC6 only keeps track of so many locals. Past that
number it leaves small things undone: a pointer goes through a second register
(`mov eax,[..]` ... `mov ecx,eax`), an address stays in a register
(`lea edi,[esi+4]`), a value is stored that nobody reads. When several of these
show up near the end of a large function, the original has more locals than
yours. Initialised locals count, also those in inlined functions
(`T* p = m_p; return p;`); parameters and plain getters do not. Add them where
they make sense: `UI_EquipInventoryTileToPlayer` gets there with three named
locals in a macro that is used 15 times and six accessors with a local.

## Exception states give the source order

The state numbers of a function with `/GX` (`mov dword ptr [esp+58h],5`) follow
the order of the source, not of the code. In a large `switch` they tell in which
order the cases were written, as far as the cases create objects.

## One getter can decide the registers

A field read through an inline getter and the same field read directly give the
same instructions but not always the same registers. Once a class's getters are
known from one function, try them in its other near misses:
`InventoryTile::GetItem`, `GetItemData` and `GetCount` fixed three of them at
once, one from 481 different bytes to 33.

## The stack slots show what the source looked like

When the instructions match but the stack offsets do not, compile with `/FAs`
and compare the slot of each variable with the original's. In
`Cell::LoadReference` (9,704 bytes) this found every remaining difference:

- Slots are given out by use, the most used variables nearest to `esp`, not by
  the order or the names of the declarations.
- Variables whose scopes do not overlap share a slot, aligned to its end. A
  slot that is too large or too small is a structure of the wrong size.
- The locals of an inlined function go with the compiler's own temporaries. An
  object in their slot was made in a small helper, not in the function.

## How a function leaves a loop

These give the same instructions nearly everywhere, but not the same registers
and slots, because each counts as a use of the variable:

- `return bResult;` in several places, or one `goto done;` to a single return.
- `if (p && p->x) f();` or `if (!p) break;` first.
- `do { } while (iTag != 'ATAD');` or an endless loop with the test at its end.
  Only in the second does a `continue` go straight to the top without the test.
  With it the order of the cases in the `switch` also shows: the last case that
  reaches the test is the one laid out before it.

## The declarations before a function

In a very large function a choice between two registers can depend on how much
the headers declare. Three unrelated additions to three headers moved 7 bytes of
`UI_EquipInventoryTileToPlayer`; leaving out any one of them put it right. After
changing a shared header run the full build, and try moving a declaration that
only one file needs into that file.

## A search that returns what it found

`if (list) for (...) if (match) return p; return 0;` as an inline helper leaves
the caller's return paths to tell how each result was passed on. All three give
the same instructions for the loop itself:

- `p = Find(a); if (p) return p; ... return p;` tests the result again and ends
  in the shared epilogue (`Cell::GetFirstReferenceOfType`, 0x004dbef0).
- `if (!p) return Find(b);` returns from inside the second loop
  (`Cell::FindReferenceOfObject`, 0x004dbd60).
- `p = Find(a); if (!p) p = Find(b);` stores each result before testing it.

## `mov ecx,this` before a call that ignores it

A callee that pops its own arguments and never reads `ecx` can still be a
method. If its callers load `ecx` with their `this` before each call, declare it
as one instead of `__stdcall`: the extra uses also decide whether the caller
keeps `this` in a register (`Cell::FindReferenceBySourceID`, 0x004dba60).

## The order of the operands of a float sum

`a + b` loads `a` or `b` first depending on how each is reached, not on the
source order. The first element of an array behind a pointer has no offset, so
it sorts differently from the other two:

    kTotal.x = pfFirst[0] + pfSecond[0];   // fld [second]    fadd [first]
    kTotal.y = pfFirst[1] + pfSecond[1];   // fld [first+4]   fadd [second+4]

When only the x of three sums is the other way round, pass the vectors to an
inline helper as pointers (`MobileObject::SetInstantVelocity`, 0x0055eba0), or
take a pointer to one and read the other as a member
(`UpdateConstantVelocity`, 0x0055e7a0).

## A getter that matches alone but not where it is inlined

`return Other();` and `p = Other(); return p;` can give the same function but
different inlined copies: only the second keeps the result in the variable's
register. If a caller of an inlined getter is a few instructions off, try the
getter's other forms that still match by themselves (`MobileActor::GetCell`,
0x00521630, held back two callers).

## std::string members

Calls through 0x00746138 to 0x007461dc go to MSVCP60.dll, nearly always for its
string class, and a member of 16 bytes that starts with an unused byte is a `std::string`; include `<string>`
and write the plain C++. `s[i]` on a string that is not `const` calls `_Freeze`,
so such a parameter is `std::string&`. How far `s = "text"` is inlined depends on
the functions before it: `PlayerBounty::SetBountyValue` (0x0055bd90) only
matches after `ModBountyValue`, its neighbour in the original.

## Getters on every field

When only scratch registers differ, read *all* the fields taken from another
object through inline getters, not one at a time. `LeveledItem::Copy`
(0x004d0920) and `LeveledCreature::Copy` (0x004cf5c0) needed five at once
(flags, chance, count, node data, item list). Of the 32 combinations only that
one matches, and adding a right getter often makes the score worse (6 bytes
without any, 1 byte too long with four), so a step by step search misses it.
One getter can also decide whether an import's address is kept in a register
(`calloc` in `Race::LoadObjectSpecific`, 0x004a7920).

## Blends of floats

`fld a; fmul b; fld t; fmul c; faddp` with `t` loaded before the other weather's
value is a sum in two statements with `t` read through a getter:
`r = (1.0f - m_f) * a; r += GetF() * b;` (`GetAmbientSunriseColor` and its 16
siblings, 0x00442610). A field compared or subtracted *before* a parameter
(`fld [this+x]; fsubr param`) is a getter too (`GetFogDepth`, 0x00443fb0). A sum
computed after an unrelated comparison is not a local but written out twice.

## Constructors with many member constructors

The first few members are built inline and the rest by calls (three colours of
17 in each weather, 0x00446320): the inlining budget again. The number depends on
the small inline functions used *later* in the body. Here it came out right with
the colours scaled by an inline `operator*=`, and `WeatherSnow` (0x0044f710)
needed one more. `fmul` delayed behind the next call's pushes after `atof` is a
local: `float f = atof(pc); m_f = f * 0.5f;`.

## A constant that is not kept in a register

When the original compares with an immediate twice (`cmp [ecx+4],2`) and yours
loads the 2 into a register, the two comparisons were not written alike: one
goes through an inline helper with a second result
(`p->m_pCur ? p->m_pCur->m_iIndex : -1`), which also explains a null check before
the comparison (`WeatherFoggy::Update`, 0x00448990).

## Which block of an if/else comes first

VC6 puts the blocks of `if (a || (b && c)) X; else Y;` in the same order however
they are written, even with `goto`. When the original has them the other way
round, the condition is an inline function that returns early
(`if (...) return false; return true;`; `WeatherRain::UpdateSoundVolume`,
0x0044a840).

## Vectors that share stack slots

Small vectors on overlapping stack slots come from inline helpers returning them
by value, or from an inner block; vectors in one block get slots of their own.
In `WeatherAshstorm::Update` (0x0044ddb0) `NiPoint3 k; k = p;` also gave the
original's copy, where `NiPoint3 k = p;` came out 8 bytes longer.

## Several bool results in one function

`neg; sbb al,al; inc al` where yours works in the full register: every
`return a == b;` of the function was `if (a == b) return true; return false;`.
Change all of them together; with only some changed the size is wrong
(`BaseObject::IsEditorMarker`, 0x004f1030).

## A loop counter used after its loop

A register loaded with the loop's end value before the loop, and read much later
on a path that never sets it, is the loop's own counter: `int i;` at the top of
the function, used by every loop and by the code between them
(`WeatherThunderstorm::Update`, 0x0044c760, picks the thunder sound with it).

## Integers divided or scaled as floats

* `fild a; fidiv b` is `(float)a / (float)b`; `fild a; fild b; fdivp` has the
  divisor in a local first: `float fB = b; ... a / fB`.
* The stack cleanup after a call comes *after* the `fstp` of its scaled result
  when the scaling is a second statement: `double f = Rand(0); f /= 32767.0;`.

## The source order of switch cases hides in the inlining budget

For a `switch` on scattered values the compiler lays the cases out by value,
so swapping two cases in the source can give identical code. The order still
matters: inlining decisions are taken in source order, and each call site gets
a share of what is left of the budget. If one case still calls a helper that a
case further down in the binary has inlined (or the other way round), try
other orders. A string constructor inlined completely means that few call
sites follow it. The order also decides which copy of a merged tail is kept.
With the right order, `Reference::Activate` needed no mix of `break` and
`return` to put its merged blocks where the original has them.

A sign of being on the edge of the budget: unrelated edits all change the size
to the same wrong value. Give the budget some room (fewer or lighter helpers)
before rejecting those edits.

## Arguments pushed before a virtual call may belong to the next call

`push c; push 100.0f; call [vtable+0x20]; push eax; push this; call f` is
`f(this, p->Virtual(), 100.0f, c)`, not a virtual with two arguments. Check
the slot's known signature; the wrong reading differs only in which registers
hold the vtable and the argument.

## Vector operations that build their result in the caller's object

When a chain of vector operations makes no copies between its steps, the
operations take the result as a reference and run the constructor on it:
`kResult.WindVector::WindVector(x, y, z); return kResult;`. The type has a
user-defined `operator=` and no copy constructor (`GetWindVelocity`).

## A constant multiplied as a float after `atof`

`f = atof(s) * -1.0f` multiplies by an eight-byte constant, because `atof`
returns a double. A four-byte constant means the result was made a float
first: `f = (float)atof(s) * -1.0f` (`LoadMoons`).

## Parentheses around a float expression change the code

`x = (p->f);` and `x = p->f;` can compile differently: the first loads the
value on the FPU, the second copies it as an integer. Likewise
`((float)floor(x))` can move the store that follows. Macros add such
parentheses without one noticing, so when a clean version differs from its
draft only in the order or kind of a few moves, compare the macro expansions
(`UpdateSun`, `SetNightSkyAlpha`). In `CalcSunDamageScalar` it is the other
way round: `h <= (a + b)` needs them, to add `a` and `b` in that order.

In a chained assignment they decide when the second store happens:
`m[1][1] = (m[0][0] = f());` stores `m[1][1]` before the next call's arguments
are pushed, `m[1][1] = m[0][0] = f();` after (`GetRotationMatrix`). For a near
miss with one x87 store or load out of place, try parentheses around each
assigned value and each sum before anything else.

## A division that uses up both operands

When the original divides with `fdivp` and ours with `fdivr` and a later
`fstp st(0)`, the dividend is a variable in ours. Write the complete formula in
each branch: the compiler merges the identical ends, and nothing stays on the
FPU stack (`UpdateSun`).

## A constant kept in a register because of a getter

`while (m_kList.m_uiCount)` and `while (m_kList.GetCount())` can compile to the
same test and still differ in the whole function: with the inline getter the
zero it is compared with counts as one more use of 0, and VC6 then keeps 0 in a
register for every comparison, store and push (`~ProcessManager`). When only
`test eax,eax` against `cmp eax,ebp` differs, try getters in the conditions.

## A float loaded twice for two assignments

`fld g; fstp [a]; fld g; fmul k` means two inline functions that each take the
float by value: `SetA(g); SetB(g);`. Assigning directly copies it as an integer
(`mov`), and one function with both assignments loads it once (`MobManager`'s
constructor).

## A product of two named constants loads the second one first

For `extern const float` operands, `a * b` becomes `fld b; fmul a`. The tool
suggests names by position, so check the values before adding the names: they
come out swapped when the source has the operands the wrong way round.

## One helper inlined to different depths

A helper called as a function in one place and inlined in another, or inlined
only down to its own helpers, is one ordinary inline function; the inlining
budget made the difference. Write the class with all its functions inline
instead of adding variants for the inlined callers. `PooledList` needed two
extra functions until `Find`, `Remove`, `RemoveHead` and `RemoveTail` were all
inline; then the callers and the separate copies matched from the same source.

## The last step of a search sets which list it found

`p = Next(); if (!p) { p = other; kind = 2; } else kind = 1;` shares the code
that follows; setting `kind = 1` before the test does not, and duplicates it
(`ReadyNextMagic`).

## One result variable and one return

`xor bl,bl` followed by `mov al,bl`, with `mov al,1` elsewhere, is a `bool` that
every branch sets and one `return bDone;` at the end. Returning in the branches
lets VC6 drop the variable (`TurnToFacing`, `IsInDarkness`).

## A sum computed before the test it follows

When a long float sum is mixed with the comparison of the `if` around it, the
sum was written out in both branches: VC6 moves the common part up and
schedules it together with the comparison. Computing it into a variable first
keeps the two apart (`IsInDarkness`).

## A byte compared in memory although it is already loaded

`cmp BYTE PTR [esi+0xdd],0x13` twice in a row, where ours loads the byte once,
can be an inline test that takes the struct by reference,
`IsDead(m_kActionData)`, in only one of the places (`UpdateHelplessRising`).

## A destructor that is inlined in some files only

If callers in one file inline a destructor and callers in others call it, it is
an ordinary function defined at the top of the first file. In the header it
would be inlined everywhere (`CrimeEvent`).

## Setters, with the value as an argument

Storing through an inline setter can compile differently from the plain
assignment, just as getters do for loads. Signs of one:

- a constant stored before a vtable or another field is loaded, where ours loads
  first: `pPackage->SetDone(true); pPackage->Finalize();` (`RemovePackages`)
- a field read again after a store to another field of the same object, where
  ours reuses the register: `m_kActionData.SetAIBehaviorState(3);`
  (`StopFleeing`)
- a run of resets that all come before the arguments of the next call, where
  ours moves those loads up between the stores (`OnDeath`)

One setter in the right place is usually enough to match, but use setters for all
the fields of a run; that matches as well and reads naturally.

## `p ? p->m_pX : 0` shows which way it was written

`test ecx,ecx; jne L; xor ecx,ecx; jmp M; L: mov ecx,[ecx+28h]` is
`if (!p) return 0; return p->m_pX;`. Tested the other way round, the load comes
first. When the result stays in the same register, both compile to
`je M; mov eax,[eax+28h]`, so look for the places where it does not
(`GetActorBase`, inlined in `UseItem` and `BurnOutLight`).

## A list walked to its end through a call

A loop that calls the list's getter once more before `test esi,esi`, and
ignores the result, compares with the end: `p != GetList(x)->GetEnd()`, where
`GetEnd()` is an inline `return 0` (`ActivateAbilities`).

## Zero passed in a register of its own

`xor ecx,ecx; push 1; push ecx`, with the zero shared by the zero extension of
the next argument, is a union or small struct passed by value:
`PropertyValue k; k.m_iInteger = 0; SetProperty(id, k, 1);`
(`SetCurrentMagicFromEquipmentStack`).

## Copying a point: declaration or assignment

`NiPoint3 k = p->m_kPoint;` goes through a pointer to the source (`lea` first);
`NiPoint3 k; k = p->m_kPoint;` reads its fields directly (`StepBack`,
`DriftWhileSwimming`).

## A pointer to a record's data that is tested for null

`lea eax,[esi+30h]; test eax,eax; je` can never jump: the source takes the
address of the record's data block and passes it on, or tests it, like any
pointer. Everything after it is then read from that pointer
(`[eax]`, `lea ebp,[eax+4]`), so use it for all the fields:
`SpellData* pData = pSpell->GetData(); if (pData && pData->m_cCastType == ...)`
(`WeighSpellsCuring`, `WeighAlchemyCuring`).

## The first element of a std::list

`list.front()` reads `[node+8]`, `[node+0Ch]`, `[node+10h]`. Where the original
adds 8 to the node first, the iterator was stepped with `++`:
`it = list.end(); ++it; *it`. The list goes round, so one past the end is the
first (`GetFirstPoint`).

## Two registers swapped in a search loop

In loops over a record's effects, helpers that take the record itself
(`HasEffectWithFlag(pSpell, uiFlag)`) and copy the effect's id to a local, or a
reference to the effect, decided which register the record and the effects got.
A getter for one argument (`GetActor(this)`) did the rest (`RateAttackSpells`).

## A value reached through a list node's getter

`mov eax,[eax+8]` followed by `mov ecx,eax` before a member call, where reading
`pNode->m_pData` directly loads ecx at once, is a call of the inline
`pNode->GetData()` (`FindClosestPathPoint`, `IsPathPoint`).

## A point returned as another vector type

A function that returns its local with `fld x; mov ecx,y; fstp [eax]; mov edx,z`
(x through the x87 stack, y and z through registers) converts it: the local is
an `NiPoint3` and the return type is `Vector3`, whose constructor copies the
fields one by one. Returning an `NiPoint3` copies all three through registers
(`FindClosestPathPoint`, `FindPathPointInCell`).

## Two vectors added one axis at a time

`fld [w]; fadd [l]` with the same operand first on every axis is
`v.x = w.x; v.x += l.x;`. With `v.x = w.x + l.x`, VC6 picks the order for each
axis itself (`CanTravelOn`).

## Choosing one of two values: which form was it?

`bool b = true; if (c) b = x;` puts 1 in a register before the test, and VC6
then uses that register as the mask (`test bl,ah` for `test ah,1`). Where the
original sets the register first but still tests with an immediate, the source
was `if (!c) b = true; else b = x;` (`UpdateAttackSwing`). Try the initial
value, both orders of if/else and `?:`; all four compile differently.

## `a[i] += n` against `a[i] = a[i] + n`

`+=` takes the element's address once (`lea ebx,[esi+ecx*4+58Ch]`). An index
kept in a register, with the element read and written through
`[esi+ebx*4+58Ch]`, is the sum written out, here with a getter for the index:
`a[p->GetSpecialization()] = a[p->GetSpecialization()] + n;`
(`ProgressSkillLevelIfRequirementsMet`).

## A member read again on every use

Where the original reloads `[edi+4]` in the loop test, the body and the call,
there was no local for it. A cached pointer is the usual reason for code that is
a few bytes short (`RemoveItemDataFromStack`).

## Getters inside getters

Functions that reach their data through several objects used a getter at each
step: `g_pDataHandler->GetNonDynamicData()->GetGameFiles()`. One getter alone may
change nothing, so try them together. Reading a record's text back from its
source file (`LoadBookText`, `DialogueInfo::LoadId`, `DialogueInfo::GetText`)
always goes this way. Two more details from there: a new object is kept in its
own local until it is set up, and then assigned (`LoadId`); and a pointer loaded
between two tests was declared in a block between them (`GetText`).

## A float result compared by the caller

When an inlined function's default result stays on the x87 stack
(`fld zero; fst [d]`), it has one result variable and one return, and the caller
keeps the result in a local before comparing it (`IsSwimmingDepthAt`).

## A value held in a local before it is combined

`fld [dt]; fmul st,st(1)` and a later `fstp st(0)`, where ours multiplies the
stacked value by memory (`fmul [dt]`), means the other operand had a local of its
own: `float fDeltaTime = g_pWorldController->m_fDeltaTime; f(-(fDeltaTime * fCost));`
(`ApplySwimFatigueCost`, as in `ApplyRunFatigueCost`). In a comparison the sign is
`fld [field]; fcomp st(1); fstp st(0)` where ours has `fcomp [field]`:
`float fHalf = ...; float fLeft = m_fHoldBreathTime; if (fLeft < fHalf)`
(`SurfaceForAir`).

## Starting values and `+=`

A cost built as `f = base; f += factor * x;` keeps `base` in the variable's own
stack slot. `f = base + factor * x` with `base` in a local swaps the two slots
(`ApplySwimFatigueCost`).

## One condition for both signs

`if (f > 0) { if (f < limit) return; } else if (-f < limit) return;` compiles to
two comparisons with the limit. `fabs` or `f > 0 ? f : -f` has one
(`ModFatigue`).

## Smart pointers assigned from each other

`cmp ecx,[edi+2Ch]` followed by a second load of `[edi+2Ch]` after the release is
an assignment from another smart pointer, by reference. Assigning a plain
pointer loads it once (`Collision::operator=`).

## A parameter's stack slot used for a local

When a float local lives in the slot of a bool parameter, the parameter was kept
in a register all through, so it is used at the end: `if (b) {...} else if (...)
{...} f(b);` with one call after both branches. VC6 copies the call into the
short branch itself; writing it there twice changes the registers
(`MobileActor::JumpingFalling`).

## Constants for part of a vector

`mov ecx,[ZERO.x]; mov edx,[ZERO.y]; mov [z],const`, with ZERO.z never read, sets
the three fields one by one. Copying ZERO and then setting z reads all three
(`AdjustHeightTo`).

## Calling a method on something an inline function returned

If the arguments include a smart pointer by value, `Get(p)->Add(sp)` with an
inline `Get` adds an exception frame, as the argument exists while `Get` runs.
A plain cast there does not (`SetModelNode`).

## The address of a member taken before it is used

`lea ecx,[esi+254h]` well ahead of the virtual call on it is a pointer declared
earlier: `Statistic* pStrength = &m_akAttributes[ATTRIBUTE_STRENGTH];` before the
statements in between (`CalculateWeaponDamage`).

## An assignment inside the condition

`fld st(0); fcomp [zero]`, a copy pushed and popped where ours has
`fcom [zero]`, is a float assigned in the condition that tests it:
`if ((fDistance = GetHitDistance(...)) != 0.0f && fDistance < *pfClosest)`
(`ConsiderWeaponHit`, `IsCloserTouchHit`).

## An extra stack copy of an object pointer

`mov ecx,[m]; mov edi,ecx; mov [esp+x],ecx` before nested calls means the member
is written out twice, with no local:
`m_pNPCInstance->GetRace()->GetHeight(m_pNPCInstance->IsFemale())`
(`SetupCameras`).

## A game setting chosen by a condition

Two separate pushes of the setting's number are two calls in an `if` and `else`.
`f(c ? A : B)` computes the number without a branch when the two are close
(`CombatSession::Cast`).

## Vector members changed through a reference

`lea edi,[esi+50h]` kept for a run of loads and stores to a vector member is an
inline helper that takes it by reference: `Scale(kVelocity, fSpeed)`
(`MobileProjectile::InitPhysics`).

## `list.clear()` against an erase loop

A loop over a `std::list` that keeps the end in a register and calls
`erase(iterator)` out of line is `clear()`, inlined two levels deep. Writing the
loop by hand inlines the `erase` as well (`AIPath::EraseLists`).

## Setters use up the inline budget

When point copies and list functions are called in the original but inlined in
ours, the function used more inline setters than the draft. Turning plain
assignments to members into setters moved `StartPathTo` from 767 differing bytes
to its last 19. A setter on a freshly created object also changes the next scratch
register (`ActorAnimationController`'s constructor).

## A shared reset function in constructors and destructors

A constructor and destructor that both store the same fields in the same order
inline a member function that also exists by itself. Take the order of its
statements from them: by itself it may compile the same in several orders
(`ActorAnimationController::Reset`).

## An int kept before it becomes a bool

`cmp eax,ebx; setne al` with a zero in ebx, where ours has `test eax,eax`, is a
call's result in an int local, tested in the next statement
(`PlayerAnimationController`'s constructor).

## A point returned through another type

`fld [y]` kept on the x87 stack while x and z go through integer registers is an
`NiPoint3` local returned from a function whose result is `Vector3`
(`GetPointOrOrigin`).

## Exception states depend on what was compiled earlier in the file

`mov byte ptr [esp+x],n` after a base class constructor, inside `new T`, marks
that the base would have to be destroyed if the rest of the constructor threw.
VC6 leaves it out when the functions called there were already compiled in the
same file, since it then knows that they throw nothing. So the state shows
whether a function came first in its file: a state too many or too few is fixed
by the order of the functions or by moving one to another file, not by changing
it (`WaterController::CreateWaterNode`, `MouseController`'s constructor).

## Finding the exact form of a shared inline function

When a small inline function is called in some places and inlined in others, its
form decides the inlining budget everywhere. Take every function that uses it
and compare them all for each candidate form: only one fits all. `SetField` in
`render_properties.h` was found from four functions, down to a redundant
`& 0xFFFF`.

## Smart pointers: `sp->` against `sp.m_pObject->`

The conversion to a plain pointer and `operator->` are inline functions and use
up budget; reading `m_pObject` does not. When the release of an old pointer is a
call to `DecRefCount` in the original but inlined in ours, use the conversions
(`ImageScene::CreateNode`).

## An early return instead of a condition around the rest

With a smart pointer parameter passed by value, `if (!sp) return; m_sp = sp...;`
and `if (sp) m_sp = sp...;` release the parameter in a different order
(`PropertyList::Set`).

## A flag for a temporary with an empty destructor

`mov dword ptr [esp+x],1` before a call's arguments, never read again, marks a
temporary that has a destructor, made in a branch such as the `new T(...)` null
check. The class needs an empty destructor even if it does nothing; when the
temporary's address is taken with `lea` after the other arguments are loaded, its
constructor is inline and calls another function
(`WorldControllerRenderTarget::CopyToReadback`).

## Copying a NiPointer

`NiPointer` in `include/ni` has no copy constructor or assignment from another
`NiPointer`, so the compiler copies the pointer without counting it. Pass and
return `sp.m_pObject`, or cast to the plain pointer.

## A last step shared by both branches

When both branches of an `if` end with the same code and the original has it once
(or once whole and once merged into the end of the function), write it after the
`if`, not in each branch. VC6 may still copy it into a short branch by itself.
Written twice, it also changes which registers are saved and whether a zero is
kept in one (`SetOpacity`, `ReleaseNockedProjectile`).

## `if (!p) return;` against a block

The two forms of the same test schedule the code after them differently. When
only the order of a few loads and stores differs near the start of the rest, put
it in the block: `if (p) { ... }` (`TeleportToNearestMarker`).

## No local copy of a value that is changed and stored back

`int i = p->m_i; i--; p->m_i = i;` keeps `i` in a register for the rest of the
function. If the original compares the member again afterwards, or has other
registers free, change the member directly (`Inventory::RemoveItemCount`).

## The current list element in a local, the removed one through its iterator

In a loop that removes elements, `T* p = *it;` for the tests and the first uses,
and `(*itRemove)->` for what comes after a call, are different code: the first
stays in a register, the second is read from the list node again. Look at each
use on its own; mixing them took `VFXManager::Remove` from 349 different bytes
to a match.

## A getter for an array's size in a loop condition

`i < a.GetSize()` and `i < a.m_uiSize` can give the index and the element each
other's registers, and through them move a pointer (such as `this`) that lives
across the loop. Try the getter when only that swap is left
(`VFXManager::CreateEffect`).

## A float passed on by an inline helper

A float passed by value to an inline helper that passes it on to a real call is
stored and pushed again; written at the call, `fstp [esp]` writes it straight to
the argument. If the original does that, leave the call out of the helper
(`VFXManager::CreateFromSaveData`).

## A chunk loop with `continue`

`for (tag = GetNext(); tag; tag = HasNext() ? GetNext() : 0)` with `continue`
for each chunk that is not usable gives one shared step at the end of the loop,
with no `goto` (`VFXManager::Load`).

## The first function in a file gets copied exits

VC6 compiles the first function of a file differently: a `return` that jumps to
the common exit gets its own copy of the exit code when that is short. In any
later function the jump stays. So when the only difference is a `jmp` to a
shared epilogue where ours has the epilogue twice, put another function before
it; its contents do not matter. A helper that is only ever inlined does not
count (`LoadScreenManager::Render`; `MobileActor::StartPathTo` matches this way
too).

## Exception states show the order of switch cases

VC6 may place the cases of a small `switch` in reverse order, but it numbers the
exception states of their temporaries in source order. Read the order of the
cases from the state numbers, not from the addresses
(`LoadScreenManager::Render`).

## Stack slots of temporaries from a helper

Temporaries made inside an inline helper can share a stack slot between calls;
temporaries made in the arguments of the call each get their own. If the
original has one slot per call, pass the temporary's value to the helper
(`Click(camera.GetCamera())`) instead of making it there.

## Out-of-line copies of inline constructors

An inline constructor that the original also has as a function of its own comes
out of any file where it is called and not inlined. It can be registered from
that file, even when the calling function does not match yet
(`TextureMap`, `PackedColor`).

## A -1 in a register that is compared with a byte

`or ecx,-1; cmp dl,cl; ... mov [x],ecx` means a `signed char` compared with -1
and an `int` set to -1 share the constant. With `unsigned char` and `0xFF` the
compiler uses two constants, `cmp byte ptr [..],0xFF` and `mov [x],0xFFFFFFFF`.
So the form shows whether a byte array is signed
(`AnimationData::m_acAnimGroupLayers`).

## Clamping into a new variable

`float fClamped = f; if (f > 1.0f) fClamped = 1.0f; else if (f < 0.0f) ...`
keeps `f` on the x87 stack and reads it again from memory for each comparison
(`fld f; fld f; fcomp`). Changing `f` itself, or an inline clamp function,
compares the value on the stack (`fcom`) (`AnimationData::SetHeadMorphPhase`).

## A point copied field by field

Copying a member `NiPoint3` with `=` first takes its address (`add ecx,8`) when
it is not at the start; three assignments of `x`, `y` and `z` read it through
the object's own offsets (`AnimationData::GetMovementDelta`).

## Three floats that are really a point

A position declared as `float[3]` is still copied as a point: `*(NiPoint3*)a =
*(const NiPoint3*)b` against three assignments changes the registers, and what
is inlined after it. When a constructor with three such assignments is off
later on, for instance in a string's assignment, copy the point as a whole
(both constructors of `CrimeEvent`).

## Which `return 0` the others jump to

When several branches end in `return 0` and the parameters have destructors, VC6
sends them all to the copy that comes last in the source. If only the targets
of such jumps differ, change the order of the returns; a `goto` to a shared exit
at the end moves the target there (`LockRenderTarget`).

## Assigning one smart pointer to another

`mov esi,eax; test esi,esi; je; inc [esi+4]` after a pointer that was just
tested is the assignment from another smart pointer, which reads the pointer
from it each time. Assigning the plain pointer drops the second test
(`LockRenderTarget`).

## A list's insert that calls _Construct

`std::list::insert` inlines `_Construct` for an element that is copied field by
field, and calls it when the element's class has a copy constructor of its own.
So the call shows what the element is, even where the fields look the same: the
points of a path are `WorldPoint`, not our `NiPoint3`
(`std::list<WorldPoint>::insert`).

## A returned object used as an argument

In `f(g())` VC6 lets `g` build its result right in the argument's stack slot
(`sub esp,0Ch; mov ecx,esp; push ecx`) only if the class has both a copy
constructor and a destructor, which may be empty. Without the two it goes to a
temporary first and is copied from there.

## A field read again in a nested helper

Where the original reads a field again that it just had in a register, the
second read may be in an inline helper that calls an inline getter on its own
parameter: VC6 does not share that read with the one outside. `StopActor(p)`,
which tests `p->GetActorBit(9)` itself, matched where the same lines written
out did not (`AIPath::WalkToNextPoint`).

## Two points set to zero together

`NiPoint3 kMin; NiPoint3 kMax; kMin = NiPoint3::ZERO; kMax = NiPoint3::ZERO;`,
with both declared first, differs from initialising each where it is declared
(`AIPath::SetBounds`).

## A flag tested twice around another test

`shr eax,2; and al,1; je; ...; test dl,1; jne out; test al,al; je out` is a
helper that returns the same flag twice, through an inline getter:
`if (GetFlag() && pOther && pOther->GetDisabled()) return false; return GetFlag();`.
VC6 keeps the getter's result in al and tests it again. With a `bool` local set
in one place and cleared in another it spills the bool to the stack, or leaves
early, whatever else changes. This is `MobileActor::IsActive` where it is
inlined (`IsActiveInline`).

## A loop that ends in je and jmp

`call GetNext; test eax,eax; je end; jmp top`, where a `for` ends in a single
`jne top`, is `if (p) do { ... } while (p);` with a `return` inside
(`GetFriendsState224`).

## A point passed by value, written through `mov eax,esp`

`sub esp,0Ch; mov eax,esp; mov [eax+4],edx; mov [eax],ecx` is a class with a copy
constructor (`WorldPoint`). A plain `NiPoint3` is stored in order through the same
register (`CombatPhysicalHitDetection`). If the callee was matched with a scalar
last parameter that it only takes the address of, check its callers: it may be
this point (`ConsiderWeaponHit`).

## A `bool` function that sets all of `eax`

`xor eax,eax` / `mov eax,1` in a function whose callers test only `al` is a single
`return a || b || c;`. `if (...) return true; return false;` sets `al` alone
(`IsAttackingOrCasting`).

## Which of two loop counters comes first

In a loop over pairs, `xor ecx,ecx` (the element's offset) after `mov edi,1` (the
inner loop's start) and `add ecx,40h` before `inc edi` means that the outer
element has a pointer of its own: `Collision* pCollision = &m_pCollisions[i];`.
With `m_pCollisions[i]` written out each time the two swap places
(`MobileActor::GatherCollisions`).

## A flag passed on without a stack slot

`and al,1; je L; ...; je L; xor al,al; L: push eax` is the test written in the
argument: `Enter(IsInSimulation(p) && p->GetDisabled() ? false : IsInSimulation(p))`.
An inline function returning the same thing stores the flag on the stack first
(`MobileProjectile`'s copy constructor).

## One load of a flags field for two inline tests

`mov edx,[ecx+10h]; mov eax,edx; shr eax,2; ...; shr edx,10h` reads the field once
for `IsActiveInline()` and the test after it. This needs the object in a local
(`MobileActor* pMobile = pPlanner->m_pMobileActor;`) and the second test behind a
getter; with the object read through its owner each time, the flag is spilled and
the field loaded again (`ProcessManager::IsFighting`).

## Which side of a two-way test jumps back

For `flag ? a : b` as a condition, `je back; jmp body` on the first half and
`jne back` on the second is the negated form: `if (!((flag && x) || (!flag && y)))`.
Written as `(flag && !x) || (!flag && !y)` the first half becomes `jne body; jmp back`,
one byte shorter; `?:` and an inline helper store the result first
(`DetachHelperShapes`).

## A point argument stored coordinate by coordinate

`mov ecx,esp; mov [ecx],edx; mov edx,[eax+4]; mov [ecx+4],edx; ...` is a parameter
with a converting constructor, built from another type (`Vector3` from `NiPoint3`).
A plain copy of the same type loads ahead of the stores
(`Creature::CloneNewModelWithBodyParts`).

## Three endings: a literal true, a literal false and the variable

A function that zeroes a bool register at the top, returns it (`mov al,bl`) on one
path, and has separate `mov al,1` and `xor al,al` endings on others, holds an inline
helper with literal returns: `if (p && Helper(p)) bResult = true; return bResult;`.
Written out by hand, the variable is folded into a constant and its register is gone
(`SwapBoundArmor`).

## Getters that make two branches share one ending

When both branches load the same kind of pointer and ours repeats the function's
ending after each, read the pointers through inline getters
(`pMobile->GetReference()->GetSceneNode()`) instead of the fields. VC6 then joins the
branches before the test that follows (`CanEndWaterWalking`).

## A field tested in memory and read again

`cmp [esi+28h],ebx; ...; mov ecx,[esi+28h]` where ours loads the field once and keeps
it: the second read goes through an inline getter, for example an indexed one over the
same fields (`GetStack(3)` in `RemoveBoundArmor`).

## Registers saved only after the null check

When the original tests an argument and returns before it pushes the registers the
rest of the function uses, the rest is an inline helper: `if (!p) return 0.0f;
return Helper(p);`. Written out in one function, VC6 pushes them all first
(`GetCurrentMoveSpeed`).

## `lea` for a sum that is only passed on

`lea eax,[edi+ebp]; push eax` where ours adds into one of the registers: the operand
is one variable shared by several branches, not a new local in each
(`NPC::ModDisposition`).

## A function that needs the rest of its file

The shape of loops and endings can depend on what was declared and compiled before.
Before trying padding, put the function where it belongs, after the other functions of
its class, and keep the file's include order (`BodyPart::CreateNode`).

## Switch cases that VC6 merges

When ours jumps from one case into the identical start of another and the
original keeps them apart, read the shared global through a getter in every case
(`GetSpellFailureSound`).

## A list's element that is a class around a pointer

`std::list<Spell*>::push_back` inlines `_Construct`. Where the original calls
it with the address of a copy made before the search, the element is a small
class with a copy constructor (`CombatSpell`), and the new element is built
first: `CombatSpell kSpell(pSpell); if (!Contains(...)) push_back(kSpell);`
(`CombatSession::AddSpells`). Users that only read the list do not change.

## Points returned by value show when they are inlined

`f(&kPoint)->y` twice with one `kPoint` compiles like two calls to a function
that returns a `NiPoint3` by value: the temporaries share a stack slot. Inlined
into another function, the two temporaries get a slot each. So a helper that
matches on its own but uses one slot too few where it is inlined calls
functions that return by value (`GetModelDepth`).

## Which operand of a product is loaded first

`fDot = a.x * b.x; fDot += a.y * b.y;` may load either factor first, whatever
the order in the source. `fDot = a.x; fDot *= b.x;` fixes it: the first one
assigned is loaded (`CombatBlockRoll`). In a product of three,
`a * (b * c)` moves the last factor to an `fimul` at the end
(`CombatHitRoll`).

## A difference passed straight to the conversion

`FloatToInt(fAttack - fDefence)` gives the difference its own temporary, and
with it the order of all the stack slots; `fAttack -= fDefence;` first shares
`fAttack`'s (`CombatHitRoll`).

## Several branches that end in the same test

Branches that each end in a call and a test merge only when every branch
assigns one shared variable (`bCanSee = ...;`) and a single
`if (bCanSee) ...` follows them (`CanReachActor`).

## A length whose square is summed first

`float fSum = x * x + y * y + z * z; float fLength = (float)sqrt(fSum);` keeps
the original's x87 order where one expression does not. When the vector is
built by its constructor with a constant 0 for z, VC6 folds the z term away, so
code with two terms may still be a 3D vector (`CombatBlockRoll`).

## A point copied through a function

Some copies of a `NiPoint3` call a three-float `operator=` at 0x0040a7e0. Use
`CopyPoint` in `game/point_argument.h`; its pointer parameter also settles the
registers around it (`MobileActor::StartCombat`, `CanReachActor`).

## List members that are called although they are tiny

When the original calls `begin()`, `erase` or `_Buynode` and ours inlines them,
the class has accessors that used up the inline budget. Give it real ones
(`HasDestination()`, `SetFinished(true)`) before trying anything else, and move
a block that takes the next element into a small helper: calls nested in it get
a smaller share. `GetFirstPoint(list)` instead of `front()` gives the
`mov ecx,[eax+8]; add eax,8` that reads the element (`PursuitData::Update`).

## A search with two exits at the end of the function

A helper that searches a list, restores its cursor and returns *the value the
caller tests*, not the element, lets VC6 fold the not-found case into the
caller's branch. Written as `if (p) { do { ... } while (p); }` that exit moves
behind the end of the function, where a `for` keeps it in line. It can also
free the register that then holds zero (`MobileActor::StopCombat`).

## A flag cleared in memory

`and dword ptr [esi+10h],mask` where ours loads, masks and stores: clear it
through a reference, `ClearFlags(m_uiFlags, 0x10000)` (`MobileActor::StopCombat`).

## Casting accessor or typed field

An inline `GetSession()` that only casts a `void*` field keeps VC6 from sharing
the load and push that start two branches. Give the field its real type and use
it directly (`MobileActor::UpdateCombat`).

## Products and vectors in inline helpers

- `h * 0.03125f * 0.85f` becomes one constant. When the original multiplies
  twice, the first product comes from a helper that returns `(float)(...)`.
- A type with a copy constructor (`WorldPoint kAxis = g_kAxis;`) loads all three
  components before a dot product; a plain `NiPoint3` loads them one by one.
- Normalising in a member function keeps a component on the x87 stack where a
  function taking a reference reloads it (`GetHeading`).
- `return p->IsKindOf(rtti) ? p : 0;` as its own helper, called after the null
  test, gives `neg/sbb/and` (`IsLineBlockedByObject`).

## Stopping early in the source shows in the stack slots

An early `if (fReach >= 1000.0f) return 1;` instead of a wrapped block, and an
output variable declared before the pointer it is computed from, settled all the
slots of `CombatSession::HoldRange`.

## Lessons from the AI frame loop

- **The same null check twice** (`test esi,esi` again right after another check
  passed) means the pointer was read twice: `if (!p->m_pActor || ...) continue;
  MobileActor* pActor = p->m_pActor; if (pActor && ...)`. VC6 merges the two
  loads after it has decided about the branches, so the second check stays
  (`ProcessManager::FindActorsInProximity`).
- **Compiler-made copy operators spend the inline budget.** `ActionData` is
  copied by calling `operator=` twice, and copied field by field the third time,
  the first `NiPoint3` in place and the rest through calls. It takes the operator
  as a real inline (`game/action_data_copy.h`) and the right number of small
  setters around it (`MobileActor::ReturnFromCombat`).
- **A counter and a pointer that move together** are one `for` with both:
  `for (i = 1, p = a; i <= 8; i++, p++)`. With `a[i - 1]`, VC6 shares the
  starting 1 with other constants (`ProcessManager::AddConfiguredPackage`).
- **A shared last call in a switch** can be one call in each case that VC6 has
  merged. Written once after the switch, the registers differ.
- **A constant's address says what it is:** `0x00746468` is 0.0f and
  `0x00746470` is 1.0f. Read the bytes before calling a comparison "with zero".
- **Only the length of one jump differs:** the jump goes somewhere else. In
  `MobileActor::ScanForTargets` that showed that a block belongs inside an `if`.

## Lessons from maintenance round 211

- **Guards that share one `return false` at the end** are nested
  (`if (a && b) { ...; return true; } return false;`). Early returns give each
  guard its own copy (`CreatureInstance::AttachWeapon`).
- **`x & 4` and `(x >> 2) & 1` differ:** `test byte ptr [m], 4` is a plain mask,
  `mov`/`shr`/`test al, 1` is a getter that returns the bit.
- **`mov eax, [field]` between a flag test and its branch** loads a value that
  both sides return: `if (flag) return p ? p : this; return p;`. Read what each
  branch returns before trying other orders; the draft of
  `Creature::GetSoundGenCreature` returned the wrong thing.
- **A `break` that leads to the shared return**, then `return 0`, is what puts
  the `return 0` ahead of the second half of a switch's comparisons
  (`Object::GetUniqueReference`).
- **Pushes come after the first branch** when the search loop leaves with a
  found flag and `break`, not with a `return` of its own (`Faction::SetReaction`).
- **VC6 always copies a returned class** when a wrapper returns what another call
  returned. A 20-byte wrapper that hands its own result pointer on was written
  with a pointer parameter (`Reference::GetBoundingBoxMin`).
- **Keep a callee from being inlined** by defining it after its caller in the
  same file (`CreatureInstance::DetachWeapon`).

## A stack slot for each point: results returned by value

Many `NiPoint3` temporaries, each with its own slot, are calls of a function
returning `NiPoint3` by value, used directly in the expression
(`GetPlacePositionNear`: the eight corners of a bounding box). Declare such a
function both ways when others pass the result pointer on. Taking the largest
of them with `__max(y, x)`, brackets included, settled the last bytes; a
conditional expression written by hand did not.

## Branches whose temporaries do not share slots

Two branches that could share stack slots but don't are one inline helper,
called inside a condition: `if (!JamDoor(...)) return;`
(`CollisionResolver::PropTransferVelocity`). If another variable does share a
slot with them, the code after it is an inline helper of its own.

## Flags set at the start

The order in which a function declares its flags is the order of their first
stores (`Cell::ReloadReference`).

## Adding a vector with two zero components

`velocity += NiPoint3(0, 0, g * dt)` through an inline helper leaves copies of x
and y onto themselves through integer registers, since VC6 drops the `+ 0` but
not the store. `kVelocity.z += g * dt` has no such copies. Read the time step
into a local first (`MobileProjectile::UpdateVisuals`).

## A distance with z in memory and x and y left on the x87 stack

This is a `Vector3` filled by `Set(...)` whose length is an inline member that
returns `double`: `return sqrt(y * y + z * z + x * x);`, stored in a `float`.
The same sum in a free function, returning `float`, or on a vector built by its
constructor each give other code (`Vector3::GetLength`; found by
`MobileProjectile::UpdateVisuals`, it also solved
`EnterLeaveSimulationByDistance`).

## A small colour or point class with its own copy

A class of floats with a memberwise copy constructor keeps its first member on
the FPU stack and moves the others through integer registers; one that VC6 copies
by itself moves all of them alike. `LightColor` (light_color.h) needed the first
form for 0x005623c0 and 0x004d3580, where a plain `NiColor` is always a few
instructions off. An `operator+` that fills a named local and returns it was part
of the same match.

## Point constructors that stay calls

The files of the mobile objects and their collisions call NiPoint3's three-float
constructor (0x004057e0) and copy constructor (0x0040a7e0) and only inline the
assignment. Use `Point3` (point3.h) there. `Point3::Set` is the constructor called
on a point that exists already.

## A base class after the vtable

A destructor that takes `lea ecx,[this+4]` through a null check destroys a base
class that has no virtual functions, not a member: a member's address needs no
check. `~MobileObject` (0x0055e490) does it for `MobileTypeTag`.

## Copies of one struct that are inlined to different depths

A struct copied three times in a function can be inlined in full once and have
calls for its points in the other places (0x0055f6b0). The copies are then not
written alike: the two with calls go through a helper (`SetCollision(this, i, k)`),
the third is direct. Helpers that come later count as well: the function matched
only with the counter's `++` in one of its own. Sweep the helpers with an empty
inline function first to learn how many are missing, then find real ones.

## A cast that tests twice

`and eax,edi` followed by `test eax,eax` instead of the flags of the `and` means the
cast helper has a null check of its own (`if (p) return p->IsKindOf(..) ? p : 0;
return 0;`), even where the caller knows that the pointer is not null (0x004f14d0).

## `this` and the first pointer in each other's registers

When only `esi` and `edi` are swapped between `this` and a smart pointer's object,
read the pointer into a local once, test the local and pass it on, but read the
member again further down (0x004f1670).

## Lessons from loading and cloning models

- A helper that gives a yes or no from a flag, `if (flag) return false; return true;`,
  matches as a function of its own and inlined in a test. A computed bool only
  matches as a function of its own (`BaseObject::IsActorInstance`, 0x004f0ff0).
- `MeshData* p = a->b->c; p->F(m_x)` and `a->b->c->F(m_x)` load `m_x` and the
  pointer in opposite orders (0x004f02c0).
- Two path buffers of the same size on the stack are often one of the function's
  own and one of a base version that it calls and that is inlined (0x004f0400).
- How far a chain of helpers is inlined depends on every wrapper in it. A one-line
  method around the hash map's removal made the rest of `ReleaseKeyframes` go
  inline as in the original.
- `if (p) { ...; return true; } return false;` and an early `return false` put the
  two exits in different places (0x004ee720).
- A constant kept in a register across two compares of a field, where the original
  uses it directly, can mean the field is read through an inline getter.
- A case that falls through to `default` decides the order of the blocks, so try
  it before you reorder the cases.
- Assign to the parameter (`pReference = 0`) if the original has no second copy of
  it.
- An object that is made in one branch and also returned: make it in a variable of
  its own, use it, and then assign it to the result. Zero then stays in a register.

## Lessons from replacing made-up classes

- Taking a list out into a local (`IteratedList* pTextures = a->b->m_pTextures;
  pTextures->GetAt(i)`) loads the global before the index is pushed. The chained
  form came out one byte short (`Landscape::GetTextureAt`, 0x004ccfb0).
- A colour returned by value needs a class with a copy constructor. A plain struct
  of three floats used one register too many
  (`MobileObject::GetLightEffectDiffuseCol`, 0x0051a8a0).
- In a loop over an array of smart pointers, read the element into a plain pointer
  once, test that and pass it on; assign zero to the element itself
  (`WaterController::DeleteSurfaceTiles`, 0x0051e170).
- `delete[]` on objects with a destructor is inlined while the budget lasts. A call
  to the vector deleting destructor (`push 3`) means that it ran out there, for
  example because the `delete[]` is in an inline helper.
