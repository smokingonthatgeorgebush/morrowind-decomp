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

Two inline calls next to each other in a nested helper are judged in order. When
the original inlines the first and calls the second, the second must cost more
than the first: more sites alone make VC6 refuse the first one as well. In
`MobileActor::KeepFacing` (0x005268f0) `SetFacing` tests `IsActiveInline()` and
then `IsDyingOrDeadAnim()`, and only the last use of the second is a call. Two
things were needed: `IsDyingOrDeadAnim` reads its field through
`GetActionData()`, and four inline calls follow the last `SetFacing`
(`(GetMovementFlags(this) & LEFT) || (GetMovementFlags(this) & RIGHT)`, which VC6
folds into one test, and `SetMovementFlags(this, GetMovementFlags(this) & ~...)`).
To find such a pair, first add empty inline calls as a probe and read off how many
sites the match needs, then look for the real calls. The dearer
`IsDyingOrDeadAnim` also let `StartPathToActor` (0x0052fc50) call `StopFleeing`
directly, where the cheap one had needed a helper around the call.
Where an extra site goes matters. A getter between two nested sites lowers the
share of the first one only. In `UI_ReportStolenBarterItem` (0x005a67d0) the
original calls `_Eos` in a string assignment but inlines a later `push_back`:
getters after the assignment and before the `push_back` gave that, while two
more sites behind the `push_back` pushed its `insert` out of line as well.
Whether a helper is used before or after a nested site matters, so sweep the
two parts separately. `new AIPath` in `AIPackageTravel::IsRunning` (0x00534330)
builds four lists: the original calls `_Buynode` for the first three and
inlines it for the last. A helper for the repeated "stop and finish" block gave
that only when the two blocks before the `new` used it and the two after it
were written out. Used everywhere, or nowhere, it matched in no variant.

The declared cost of a getter in a shared header matters as much as its use.
`NiNode::GetAt` (0x0041ca30) is inlined in small functions and called in large
ones, always with the node as `this`, so the node's own getter must be the dear
one: `if (m_kChildren.GetSize() <= i) return 0; return m_kChildren.GetAt(i);`
over an array of `NiPointer`s whose `GetAt` returns a reference. A flat
`i < m_uiSize ? m_apChildren[i] : 0` stays below 40 and is always inlined. Check
such a change against every user of the header at once. The `BodyPartManager`
constructor then also needs its real accessors (`SetNode`, `SetRotation`,
`GetLocalPosition`): each is one more site, and they bring the share down.

A callee refused at one level and accepted at another also shows how the helpers
are nested. Siblings are each judged against what is left, but a callee's own
callees only get a share, so a removal and the `delete` after it sit in one helper
when the original expands the first and calls the second
(`ProcessManager::RemovePlanner`, inside `FillProcessLists`). A destructor that
repeats another member's code under the same lock label calls that member: only
the extra level gives `~ProcessManager` the budget it had. Check every user of
the helper together, since each one limits its size from another side.
An inlined constructor's own statements count as well. `AIPath::TraceNodes`
(0x00545a00) calls the point copy inside the first inlined
`PathSearchNode::operator=`, and the list's deleting destructor after it, only
when the node's inlined constructor is heavy enough. `SetDistance(0); SetSteps(0);
SetCost(GetSteps() + GetDistance());` folds to the same three zero stores as
`m_iCost = m_iSteps = m_iDistance = 0;`, so the out-of-line constructor
(0x005446f0) matches with either and the weight shows only where it is inlined.
Extra statements in the caller itself changed nothing.

Before tuning a budget, fix the class from its own out-of-line copies. An
`operator=` that returns `*this` is two bytes longer than a `void` one (0x00546d60
and 0x00546db0 are `void`), and callers that test `al` show that `operator==`
returns `bool`. A form that matches one caller with the wrong return type breaks
the list's own functions.

A smart pointer that ends every path as null should lose its final release. If
yours keeps it, look for a search loop written out in the function: moving the
loop to a helper that returns the found link can let VC6 fold the release
(`BodyPart::CreateNode`).

`std::list` code shows how much of the budget was left. In
`ProcessManager::UpdateAIOneHour` (0x0056fcd0) the original expands
`push_back` and the erase loop of `clear()`, but calls `_Buynode` and the
destructor's `clear()`. Reading the fields directly expanded all of them.
About eleven more sites after the list, all one-line accessors, gave the calls
back, and many different choices of accessors matched.

In the same function a pointer local before a call
(`NiPoint3* pStart = pPackage->m_pStartPosition;`, then `GetPointOrOrigin(pStart)`)
moved which scratch register came next everywhere after it. That also decided
whether two identical `SetPosition` calls were merged into one. When registers
rotate through a whole function, look for the cause at the first one that differs.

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
* When only scratch registers differ (`eax` for `ecx`), the cause can be a load
  far above the first difference: VC6 hands scratch registers out in turn. A
  named local for a loaded value instead of the bare member restarts the turn.
  `Creature::LoadObjectSpecific` (0x0049c680) needed one for the form's flags
  before the loop and one for a chunk's size in the `DODT` case. The order of
  the `case` blocks made no difference there.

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

## Early returns in an inlined helper

An inlined helper written with guards (`if (a) return 1; ... if (b) return 1; for (...)`)
and the same helper with nested `if`s can give the same instructions and still hand the
caller's registers out differently. `Inventory::AddItemByReference` (0x00497bc0) kept a
parameter in `ebp` and spilled `this`, the reverse of the original, until the gold pile
helper it inlines was written with guards. Nothing in the function itself had to change.
When only a swap of two long-lived variables is left, rewrite the inlined helpers' exits
before trying variants of the caller.

## Failures that share the last test's body

When every early rejection jumps to the `result = false` of the function's last
test, a `goto` to a label inside that `if` reproduces it. The result variable
is declared at the top and set to `true` only after the rejections
(`Cell::ShouldSaveReference`, 0x004e12f0).

## Copying a point: initialise or assign

`NiPoint3 p = other;` took the source's address first; declaring `p` and
assigning on the next line loads the three members straight from the object
(`Cell::CreateLootBag`, 0x004ddc70).

## A point's length: member or free function

The same formula compiles differently depending on where it is. In a
member function of the point (`x * x + y * y + z * z`), the inlined copy
saves `y` and `z` in temporaries through integer registers
(`mov ecx,[z]; mov [t],ecx ... fld [t]; fmul [t]`) and reads `x` in
place. A free function that takes a `const NiPoint3&` reads all three in
place. Getters called twice make `fld`/`fstp` copies. A named sum
(`float fSquare = ...; return (float)sqrt(fSquare);`) decides whether
`fsqrt` comes before or after a neighbouring `mov`
(`Game::UpdateFrame`).

## Getters in the arguments of a long call

In a call with many arguments a field named directly is read when it is
pushed. An inline getter is read first, into a register or a stack slot,
and pushed later. So fields of one object that are all loaded before the
first inner call (`mov edi,[x+B520h]; mov ebx,[x+B51Ch]`) came through
getters. The same goes for `fld [x]; fsubr [y]` in `y -= GetSize()` and
for `fdivr` in `1.0f / GetTime()` (`Game::UpdateFrame`).

## One variable for two temporaries

Temporaries of one type share a stack slot. If two calls use a second
slot of their own for the same kind of argument, they pass one named
variable that is assigned again in between:
`PackedColor kColor(...); Show(kColor); kColor = PackedColor(...);
Show(kColor);` (`Game::UpdateFrame`).
## A call's float result that is used late

`WeatherController`'s constructor reads dozens of settings. After most of
the `atof` calls the result is used at once. Two times it is used four
pushes later, because there the reading is part of a larger expression:

```cpp
#define FLOAT_SETTING(pcSection, pcKey, pcDefault) \
    (READ_SETTING(pcSection, pcKey, pcDefault), (float)atof(pcValue))

m_fStarsPostSunsetStart = m_fSunsetHour + FLOAT_SETTING("Weather", "Stars Post-Sunset Start", "1");
```

The comma expression leaves an internal copy of the result that the
scheduler waits for. An inline function that does the same, or a local
for the result, uses it at once.

## `test eax, eax` or `cmp eax, ebx` after a call

With zero kept in `ebx`, a call's result that is compared directly gives
`test eax, eax` (`m_b = atoi(pc) != 0;`). A result that is first put in a
local gives `cmp eax, ebx` (`int i = atoi(pc); m_b = i != 0;`).

## More source, more inlining

The share of the budget that a nested callee gets grows with the
caller's own front-end size, so code that adds no instructions can bring
a call back inline. In `~WeatherController` these forms do it: testing a
pointer before its `delete`, clearing a local after the `delete`, and a
getter in place of a field. Dead assignments in a probe show how much is
missing: count how many it takes before the code is right. In the
constructor the same share must be smaller, and two more inline setters
after the place do that.
## Registers that are wrong far from their cause

VC6 colours the variables of a function in order of a score. For each
basic block, P is the number of variables and integer constants the
block uses, times 2 per loop level. A block that uses the variable adds
2 x uses x P to its score. A block that the variable only lives through
subtracts P. One unit of P in a busy loop can therefore change the
registers of unrelated code after it.

In `AttemptPotionBrew` the registers of the last `push_back` depended on
the score of the effect loop's counter. What raises P without adding an
instruction:

- A value that is loaded into an inline function's parameter or local
  counts as a variable: `GetSetting(g_pWorldController, iSetting)` counts
  one more than `g_pWorldController->GetFloatGameSetting(iSetting)`.
- So does a local that holds part of a calculation
  (`unsigned int ui = flags >> 2; return !(ui & 1);`).
- A copy of a variable or of a call's result does not count.
- A setter with a `char` parameter that gets an array element counts in
  the block that stores it.

Work out the change that is needed from the blocks first. Then choose the
helpers that give it.

## Two counters that are always equal

An effect's place in the array and the number of effects are the same
number in `AttemptPotionBrew`, but the source keeps two counters. The one
for the array becomes a stepped pointer (`add esi, 18h`), the other stays
in memory. With one counter for both, the increment uses `ecx`. With two,
and the array's counter first, it uses `eax`.

## Setters that must share a file with their helper

A method that opens with inlined stores before its first real call usually
inlines a small sibling (a `Reset()`), so it belongs in the sibling's file.
Written elsewhere it calls the sibling and every register after that moves
(InventoryTile::SetFromStack, 0x006313e0).

## Comparison call order through an inline helper

If the helper gets the calls in order but moves registers elsewhere, try a
plain comparison and change the include order in that file. In
`AttributeSpellEffect` (0x00519110), putting `world_controller.h` first
among the game headers makes VC6 SP5 call `GetAttachedMobileObject()` before
`GetMobilePlayer()` in the health bar checks. With that header last it calls
the player getter first. C++ leaves the operand order of `==` unspecified.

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

## Blocks in an odd order can be an inlined function

At the end of `MobileActor::ReactToCrime` (0x00530fb0) the original has the
blocks of `if (!iBounty || iBounty >= iLimit) { alert } else { add }` in this
order, where the same lines written out give `jge alert`, `add`, `alert`:

```asm
je   alert
cmp  edi, [esp+18h]
jl   add
alert: ...
add: ...
```

Look for a function that ends the same way before reshaping the `if`. This one
is `RespondToCrime(pTarget, iLimit, false)`, inlined. Its test is `!bAttack &&
(!iBounty || iBounty >= iLimit)`. The constant argument is folded away and only
the order of the blocks is left. A local `bool` or an inline `bool` helper gives
the same order, so that such a helper matches does not prove it was there.

A second sign was in the `std::string` that `GetValueByName` builds there: the
original calls `_Tidy` and `_Eos` in the constructor and inlines the destructor.
With `m_pData->GetValue(kName)` in the body, that pattern came up in none of
about 1,800 variants of the caller. With one more inline call after the
constructor (`PlayerBounty::GetValue`) it came up at once, and most small changes
to the caller left it alone. When only a rare mix of accessors gives the right
calls, look for a missing inline call in the callee.

A file can hold the callee, what the callee calls and the caller in that order:
`RespondToCrime` then calls `GetValueByName`, as its own copy in the original
does, and `ReactToCrime` inlines both.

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

If a constructor's last call is duplicated for both results of a nested `new`,
with no state store before it, VC6 has already compiled the callee and knows it
can not throw: the function belongs in the callee's file. When VC6 then inlines
the callee instead of calling it, the function has too few inline sites; read
and write the object's fields through accessors (`InventoryData::SplitTile`).

## A property key with half of it written

`push 0; mov word ptr [k],cx; mov edx,[k]; push 0` before `GetProperty` is an
`int` whose low half is written through a `UI_ID*`. A `PropertyKey` pushes both
zeros first.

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

The cause can also be a condition a long way from either register. In
`CombatSession::RecheckAction` (0x00539410) `this` and the weapon were swapped all
through until `if (a || b) x = 0;` in the last case became `if (a) x = 0; else if (b)
x = 0;`. VC6 merges the two stores, so the instructions are the same. To find such a
place, leave out one case or test at a time in a scratch copy and see which ones
turn the registers round, then vary how the exits are written.

## Which element a swap keeps in the temporary

`t = a[j]; a[j] = a[i]; a[i] = t;` and the same with `i` and `j` exchanged load and
store in different orders, and in a small function that moves the registers from the
top on. If the original writes `a[j]` first, the temporary holds `a[j]`
(`CombatSession::ChooseAttackDirection`, 0x005373b0). Arrays cleared with `= {0}` are
cleared in the order they are declared.
## A branch that returns, laid out behind a later loop

When `if (n) { if (Contains(x)) return 100; } else { ... }` keeps both branches in line
and the original jumps far ahead for the first, turn the test round: `if (!n) { ... }
else if (Contains(x)) { return 100; }` (`MobileActor::GetActionWeightFight`,
0x00530a20). The same function writes its werewolf condition out twice; an inline helper
for it makes a `bool` first and comes out 15 bytes long.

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
(New code should include `game/tree_map.h` instead, see "Maps in ordinary code";
`#undef _MT` leaves out the locks the original does have, in the constructor and
destructor.) Instantiate the tree base explicitly as well as the map:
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

In a handler that forwards its arguments, the event's type decides the registers.
Declared and forwarded as `Property` (a `short`), it is passed over for a saved
register and the owner gets it; as an `int`, the event takes that register and the owner
stays on the stack. The loads look the same because the whole dword is pushed
either way (`UI_EnchantSoulGemClick`).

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

## A ternary argument or two calls

`pText->SetText(c ? a : b)` and `if (c) pText->SetText(a); else pText->SetText(b);`
can compile to the same instructions, because VC6 merges the two calls. The scratch
registers after them still differ: VC6 hands out `eax`, `ecx` and `edx` in turn, and
the second call used up one more. When a later id goes to the next register in turn
and everything before it matches, try the two calls (`UI_ShowQuantityMenu`).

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

It holds for pointers too. When several branches set the same property and one of
them computes the value before it loads the id, the value always lands in the same
register because every branch goes through the `PropertyValue` setter; passing
`(int)pValue` lets VC6 pick another register and costs a byte (`UI_OpenBarterMenu`).

## A property key loaded through eax: name the key

`GetProperty(*(PropertyKey*)&g_id, ...)` can load the id into edx or ecx (6 bytes)
where the original has `mov eax,ds:g_id` (5 bytes), leaving the function one byte
long with otherwise identical code. Declaring `PropertyKey kKey = *(PropertyKey*)&g_id;`
and passing `kKey` gives the eax load. When a function reads the same property
twice, reuse the one local and assign it again before the second read.
If the object of the next call is then loaded too early, name the result as well:
`Actor* pActor = (Actor*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;`.

The same byte can hide behind other differences. In a loop with several iterators
the wrong key register also swaps the registers of the iterators before the loop and
moves the stores of the row's elements, so name the keys before reordering
declarations (`UI_MagicMenu_UpdateEnchantedItemSelection`).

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

The helper also decides when a float result is stored. With the member's getter
called in a helper that takes the object and returns through a local
(`float fMax = pPlayer->m_kHealth.GetBase(); return fMax;`), the value stays on the
x87 stack while the next call's property id is loaded; called in place, it is stored
first. Passing the member's own address or a reference fixes only one of the two
(`UI_SetUpStatBars`).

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

## A pointer's fields read before the call that fetches the object

`mov edi,[eax+4]; mov ebp,[eax]; call GetMobilePlayer; mov eax,[eax+560h]; push edi;
push ebp; mov ecx,eax` is an inline helper that takes the mobile actor as its first
argument and keeps the actor in a local:

```cpp
static inline bool IsWearing(MobilePlayer* pPlayer, BaseObject* pItem, ItemData* pItemData) {
    Actor* pActor = pPlayer->m_pNPCInstance;
    return pActor->GetEquippedItemExact(pItem, pItemData) != 0;
}
```

A helper that calls `GetMobilePlayer` itself gives the same instructions in the same
order, but there the tile that the fields come from is given its register first and takes
`edi`. With the player as an argument the two fields come first and the tile is left with
`eax`, which also brings back the `mov eax,edi / jmp / xor eax,eax` after the inlined
`new`. So when only the register of a pointer is wrong, look at who fetches the object in
the inlined call after it (`InventoryData::AddTile`, 0x00632830).

## A map find called out of line

Superseded for new code: with `game/tree_map.h` an ordinary `map::find` is called
out of line by itself (see "Maps in ordinary code"). The older notes:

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

## Pass the object to a helper, not its field

When all instructions agree but the wrong one of two parameters gets the
register, look at what an inline helper takes. `GetDistance(pCaster, pPlayer)`, which
reads both positions inside, puts `pCaster` in `ebx` as the original does;
`GetDistance(pCaster->m_kPosition, *pPlayer->GetReferencePosition())` gives the
register to `pTarget` (`CastSpellByID`, 0x00454930).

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

A loop can hide one too. `test eax,eax; je; mov ebp,[esp+14h]; je` before the first
pass, with a parameter loaded between two jumps on the same test, is `if (!p) break;`
at the top of the body of a `for (...; p; ...)`. VC6 folds it into the loop's own test
at the bottom, but not in the copy ahead of the loop. It also moves all the pushes to
the start of the function and leaves one exit (`Inventory::FindBestApparatus`,
0x0049b770).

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
- What counts looks like uses per byte: a large struct needs more uses to sit
  as low as a small variable. A use that a later merge removes still counts.
  `NPCInstance::LoadObjectSpecific` (0x004d8430) spills `this` two slots lower
  once `if (x < 0) x = -n; else x = n;` stores twice; `if (x < 0) n = -n; x = n;`
  gives the same instructions with one use less.
- Variables whose scopes do not overlap share a slot, aligned to its end. A
  slot that is too large or too small is a structure of the wrong size.
- The locals of an inlined function go with the compiler's own temporaries. An
  object in their slot was made in a small helper, not in the function.

### Which variables share a slot, and in what order

`UI_SelectBirthSign` (0x005a9330) had every instruction right and its slots wrong.
Seen there and in a few other functions of the menus, for variables of one size:

- The variables are ranked by their number of uses in memory. Of two with the same
  number, the one that reaches it first in the function goes first.
- Each one in turn looks at the slots given out so far, the newest first, and takes
  the first whose variables are never in use at the same time as it. If there is
  none it gets a new slot.
- So a slot near `esp` that several blocks use for the same kind of value is one
  variable declared for the whole function, with the uses of all those blocks. Here
  the row and the icon of an effect are two such variables, and the first of the
  three lists uses them the other way round.
- To swap two variables that are one use apart, look for a use that a later merge
  removes. Each list makes its label in both arms of the last `if`:

  ```cpp
  if (pSpell->m_cCastType != SPELL_CAST_ABILITY) {
      ...
      pRow->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
  } else {
      pRow->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
  }
  ```

  VC6 joins the two calls after it has ranked the variables. With one call after the
  `if` the code is the same and two slots are swapped.

### Equal objects in a different stack order

`MobileActor::ProcessCrimes` (0x00522040) builds a `CrimeEvent` in each of six
`case` blocks. A first version had the right size, but five of the six were in
the wrong slots. The object used most often is nearest to `esp`, and inlining
changes how often each is used: in the original only the last two blocks inline
`_Eos`, and only the last one inlines the list's `insert`. With that right, the
order was right too.

So compare the calls block by block before trying to move the variables. Blocks
that repeat the same statements inline more towards the end, as fewer inline
sites are left to share the budget. Where the original switches from call to
inline code tells how many sites come after it.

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

It can also be a threshold. `SpellEffectOpen` (0x0045fb40) reloads two spilled
locals in one order until `MobileActor` has one more member than before, and in
the other order from then on. The unit included `<typeinfo.h>`, which it did not
need; without that line it matches with 0 to 9 more members. When a header
change breaks a unit that has nothing to do with it, first look for an include
the unit can do without.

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
The two sites can be far apart and need no value in common.
`LeveledCreature::Resolve` (0x004cf870) needed `GetNPCInstance()` before its loop
and `GetData()` on the picked node after it. With only the second the function is
2 bytes long; with only the first the loop's variables get the wrong registers.
Declaration orders and types did not help.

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
* `fld [eax]; fld [eax+4]; fld [eax+8]`, kept on the x87 stack while other arguments are
  converted, is one float local per coordinate: `float fX = pFrom->x; ...
  FindPath((int)fX, (int)fY, (int)fZ, ...)`. Reading through the pointer in the call, or
  copying the point, loads each one just before its conversion (`AIPackageEscort::IsRunning`).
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

They also decide the order of a product that ends in a call. `(a - n) * f * Get()`
leaves the call's result on the x87 stack and multiplies by it before `f` (`fsubr;
fmulp; fmul [f]`). `((a - n) * f) * Get()`, or separate `*=` steps, gives `fsubr;
fmul [f]; fmulp` (`ProcessManager::RollDetection`, 0x00570600). There the integer
`n` also needed a local, or VC6 read it only after the call.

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

The same goes for a count. When the original keeps the count in `ebp` and the loop
index on the stack, and ours does the reverse, look for a branch that returns its own
result. Written `iAdded += f() != 0;` in an `else` with one `return iAdded;` below, it
still returns directly in the code, because VC6 knows the count is 0 there, but the
extra use gives the count the register (`InventoryData::AddStackTiles`, 0x00633400).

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

`this` and the counter of a later loop, swapped, can also come from an array element
that is read at the top. Read twice (`if (i != -1 && m_apItems[i]) return m_apItems[i];`),
it is kept like a variable although the second read leaves no code; read once and tested
by the caller, it is a temporary (`AIPlanner::RemovePackage`, 0x00564bd0).
## A local that is read once per pass, kept as a variable

VC6 puts a local that is read only once into the expression that reads it. The
load then takes the next free scratch register, not the one the original has.
When the original loads such a pointer into the same register before the loop
and at its end, bind a reference to the local and read it through that:

```cpp
ItemStack* pStack = (ItemStack*)pNode->m_pData;
ItemStack*& rpStack = pStack;
while (pTile->m_pItem != rpStack->m_pObject && !bWrapped) {
    ...
    pStack = (ItemStack*)pNode->m_pData;
}
```

The pointer stays a variable and gets its register with the others
(`MobilePlayer::ReadyNextWeapon`).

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

## One variable used for two actors

In a formula that is worked out for two actors, two terms that share a stack slot
(the first actor's luck and the second's) are one local that is assigned again, not
two locals: `float fLuck = pThief->...; ... fLuck = ...;`
(`MobileActor::Pickpocket`, 0x0052afd0). Two shapes from the same function:

- A clamp that loads the value first and keeps it (`fld [v]; fild; fld st(1);
  fcompp`) works on a copy: `float fResult = fChance; if (fResult > iMax) fResult =
  iMax;`. A ternary in the `return` compares with memory instead.
- `fild [iValue]; fmulp st(1)` is an `int` converted into a `float` local first. A
  product with the `int`, or with a cast in the expression, is `fimul`.

When only slots may differ, compare the two listings with every `[esp+N]` masked:
it shows whether the instructions are already right.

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

A pointer spilled into a parameter's slot can also be the parameter itself, assigned
again: a menu's event handler may write `pMenu = UI_FindMenu(id);` over the element
it was given. As a separate local the pointer gets a slot of its own and the frame is
4 bytes larger, even if the parameter is never read (`UI_QuickKeyChoice`).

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

## An early return shows how much of the budget is left

A local with an inlined destructor is destroyed at every exit, and each copy is
inlined on its own. The copy at an early `return` comes first and gets a smaller
share the more inline calls follow it. In `AIPath::AddNeighbors` (0x005460d0) that
copy has `list::clear` inlined but calls the `begin` and `erase` inside it, while the
copy at the end goes one level deeper. Compare the first copy with ours before
anything else: it tells whether the rest of the function has too many inline calls
or too few.

Accessors that add no code change the share: `p != pList->GetEnd()` for `p`, a
setter for one field, `GetChildren()` in the shared destructor. Which
ones the function used follows from trying them together; here it no longer matches
with any one of them left out. A class change has to be tried on every function
that inlines the class, because a body that matches one spelling of the destructor
does not match another.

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

The static initialisers of a file are functions too. `UI_ParagraphInputKey`
(0x00644420) alone in a file had two endings merged in the other direction; with
the file's six `UI_DEFINE_ID`s before it, it matches.

## A "something changed" flag decides which endings merge

`UI_ParagraphInputKey` handles each key in one `else if` chain and then updates
the text. With an early `return` in the last `else`, VC6 had one exit more and
merged equal endings of other branches into the wrong copy. The original has
`bool bChanged = true;` before the chain, `bChanged = false;` in the last `else`
and the update inside `if (bChanged)`. The flag leaves no trace in the code:
VC6 follows its value along each branch.

## Which `find` in a loop is inlined tells `for` from `while`

VC6 inlines calls in the order of the source. In `for (...; i = s.find(x, i + 1))`
the step comes before the body, in a `while` loop after it. When a loop has the
`find` of its step inlined and the `find` of its body called, and the budget for
inlining runs out around there, it is a `while` loop with the step last
(`UI_ParagraphInputSetText`, 0x00643780).

## A register saved after the early return

VC6 can save a register only below an early `return`, but a second `return`
inside the main loop may move the `push` up to the top of the function. If the
original pushes `edi` late, leave the loop with `goto done` to the last `return`
instead (`NPC::LoadObjectSpecific`, 0x004d6350). It also needed two variables,
one for the first tag and one for the loop's.
## An inline helper for a condition can swap the branches

`if (!a || b != p) X else Y` puts Y first here, whichever way round it is
written. With the condition in an inline helper, `if (!IsInstanceOf(a, p)) X else
Y`, X comes first and no `bool` is left over. If the original also calls
`DecRefCount` for the last smart pointer and inlines it before that, more small
helpers use up the inlining budget (`ResetReferenceToContainer`, 0x00495690).
## `xor eax, eax` after `new` can mean a repeated tail

When the null path of `new` goes through `eax` in ours and straight past the
store in the original, look at what follows the branch. If both branches end in
the same steps, write them in both: VC6 merges the copies, but the store then
matches (`Actor::CreateInstance`, 0x00496ff0).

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
`EnterLeaveSimulationByDistance`). It is also the shape of a distance that is only
compared (`IsBadPosition`, 0x0053ba20): there the `float` it is stored in matters, as
comparing the `double` directly gives other code.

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

## Lessons from moving objects that collide

- A direction that is made length 1 with `fdivr 1; fld st(0); fmul x`, where x is
  multiplied the other way round than y and z, comes from member functions of one
  class: its assignment, `Set`, `Dot` and `Unitize` (`Direction`, direction.h).
  Static helpers with the same lines do not give it (`MobileObject::ResolveCollisions`,
  0x00561020). Two loops that share one counter variable also fixed two stack
  slots there.
- VC6 copies a `default:` block to each jump that reaches it. Storing through a
  reference (`unsigned char& rucType = ...; if (b) rucType = 5; else rucType = 1;`)
  in an inline helper keeps one copy (`CollideMobileObject`, 0x0055f300).
- Code placed far away, after what follows it, can mean that the original tests
  the same condition a second time: `if (!b) {...} else {...}` and then
  `if (!b && p) ...` (`MobileActor::ResolveCollisions`, 0x00525230).
- Clearing a small array through a register (`xor eax,eax; lea ecx,[array];
  mov [ecx],eax; mov [ecx+4],eax`) is `memset`, not assignments.
- A float member pushed as an argument with `fld; fstp [esp]`, not as an integer,
  was read into a local `float` in an inline helper.
- The operand order of the last sum of a chain (`kMiddle.x + kSide.x` or
  `kSide.x + kMiddle.x`) also decides which temporary gets which stack slot.
- A wrapper around `std::list` whose destructor calls `clear()`: the loop is there
  twice, and only the second one calls the iterator's `operator++`
  (`ActiveMagicEffectList`, 0x0055c930).

## Lessons from setting up mobile actors

- A byte member that travels through the stack before a call (`mov dl,[x]`,
  `mov [esp+n],dl`, `mov eax,[esp+n]`, `push eax`) went through an inline helper
  with an `unsigned char` parameter: `HasAnimGroup(pReference, ucGroup)`.
- An int written to a char field as `mov ecx,[..]; mov [..],cl` comes from an
  inline setter with an int parameter.
- Two flag bits replaced by a number: `uiFlags &= ~mask; uiFlags |= (n & 3) << 29;`
  in two statements. A bitfield, or one expression, gives other code
  (`MobileActor::LoadActorData`).
- Four pointers cleared one by one through a register that is already zero: a
  `for` loop over the array, not `memset`.
- `or dword ptr [eax+29Ch],1` where ours loads, sets and stores: put the object in
  a local first, `Faction* pFaction = pPlayer->GetFaction();`
  (`MobilePlayer::Initialize`).
- `Function() > pObject->m_f` loads `pObject` before the call and shares that load
  with later uses; `pObject->m_f < Function()` does not
  (`MobileActor::HandleMovementCollision`).
- `jg` and not `ja` in a `switch` on what an unsigned function returned: the value
  sits in an `int` local.
- A destructor that is expanded in one place and called in others: the function
  sits in the file that defines the destructor, after it
  (`MobileActor::PickUpItem`).
- Two registers swapped through a whole function: count the uses of each
  variable. One use of the item data fewer, or one read through a helper and not
  directly, turned them around in `MobileActor::PickUpItem`.

## Lessons from the collision resolver

- **All of a vector and its length on the FPU stack.** Where x, y, z and the
  length stay on the stack across the join after a normalisation (the other
  branch loads zero four times), the length comes from an inline member that
  returns `double` and is stored with a cast: `double GetLength() const { return
  sqrt(x * x + y * y + z * z); }`, `float fLength = (float)GetLength();`. A free
  function with the same body does not give it. The caller keeps the returned
  length in a local before testing it, or VC6 skips the test.
- **The body of an inline function counts even where its result is not used.** In
  `IntersectRayPlane` the normalised direction is thrown away, yet writing the
  scaling as `x *= f` instead of `x = GetX() * f` changes the order of a sum
  further down.
- **`fld a; fmul b` or `fld b; fmul a`.** An inline getter on one side
  (`x = GetX() * f`) settles it. So does doing the whole product in a member that
  passes the parts on (`SetScaled(kPoint, f)`, `SetSum(kA, kB)`): the operands and
  the `lea` between them come out in the original's order.
  Inside an inline function that returns a scaled point, call the getters on the
  parameter itself: through a local reference to it the order changes for all
  three parts (`MobileActor::CanFlyAt`, 0x005289d0).
- **A chain of operators that return by value** (`(a + b) / t`, assigned through
  the out-of-line copy) is best written with operators declared on a type of the
  file's own, each with its address. The hidden results then get the right slots.
  A named local for the last one costs 12 bytes of frame.
- **Slots tell scopes apart.** Two vectors that share a slot were in scopes that do
  not overlap: an inline function's local and a later block's local. A slot that a
  value goes back into (the way left, then the push back) is one variable used
  twice.
- **Read a product's factor into a local first.** `f = v.Unitize(); v = v * (f *
  0.99f);` puts the `lea ecx` for `this` after the push; with the call inside the
  argument it comes before.
- **A loop whose early exits each step the list themselves** (`p = GetNext();
  continue;`) gives other register priorities than one step at the end: VC6 merges
  the copies only later.
- **A jump into the shared step just past its `lea`** shows such an early step. In
  `lea ebx,[ebp+4]; L: mov ecx,ebx; call GetNext`, one branch jumps to `L` and the
  others to the `lea`: that branch has a `GetNext()` of its own, and VC6 merged the
  two. The second call is also what puts the list's address in a register at the
  first `GetFirst()`. A pointer or reference to the list spills it instead
  (`ProcessManager::DetectPresence`, 0x00570a60).
- **An `unsigned char` parameter** passed from memory is `xor ecx, ecx; mov cl,
  [..]; push ecx`. With an `int` parameter the same call uses another register, and
  the registers after it shift.
- **Messages name inlined functions too.** The text of `ResolveMovingFalling`
  names `IntersectRayPlane`, which is expanded there and called elsewhere.

- **Two equal ends of a function: a `do { ... } while (false)` picks the first.**
  With `if (hit) { ... } else { bResult = false; } return bResult;` VC6 writes the
  end twice and sends the conditional jumps to the second. When the original's jumps
  go to the first, the source has one way out: `do { if (hit) { ...; break; }
  bResult = false; } while (false); return bResult;` (`ObjectSwimming`,
  `ObjectFalling`, `ObjectGround`).
- **Scaling a point in place** with `fld x; fmul st(1)` for all three parts, and an
  `fstp st(0)` at the end, copies the parts first: `float fX = k.x, fY = k.y, fZ =
  k.z;` and then multiplies. `k.x * f` in the call gives another order.
- **Test a named `bool`.** `cmp al, bl` on a call's result instead of `test al, al`,
  in a function that keeps 0 in `ebx`, is `bool bBehind = IsInFrontOfDoor(...); if
  (bBehind)` (`ActorHitObjectGround`).
  An inline helper that returns the call's `bool` does the same (`CanWalk` in
  `AIPackageWander::IsRunning`).
- **An inline setter holds back what comes after it.** When a store of a constant
  byte stays in front of a load or an `or` that VC6 could move above it, it was made
  through a setter (`ActionData::SetAnimStateAttack`), not to the field.
- **A `DecRefCount` that is called at the end of a long function** shows how much of
  the inlining budget the original had used. The budget is twice the size of the
  function's own code, so moving code into helpers both lowers it and uses it. In
  `DropObjectRayTests` moving two pieces (the box and the corner bits) was enough.
  Dummy calls to an inline function, as a probe, show how much is missing.
- **A `std::string` constructor that is a call at first and inlined near the end** is the same
  budget. In `UI_BuildCreateClassMenu` the 20-odd texts call it and the last four buttons do not.
  Empty inline calls as a probe showed that some 25 were missing after the last text and as many
  before the buttons. Writing the two kinds of property as setters (`SetNumber`, `SetHandler`) and
  the menu input as a getter gave exactly that. Try every combination of such helpers at once:
  each alone is far off.
- **Inline vector operators that return the result they were given** can be nested
  like the original's expression. One more local reference in such a helper changes
  the numbers of all temporaries after it, and with them which of two equal stack
  slots each gets and the order of the operands of `+`. When only that is left, vary
  the helpers, not the function.

## Lessons from retrying parked functions

- **Brackets round a whole difference count.** `float fDeltaX = (a.x - b->m_kCenter.x);`
  and the same line without the brackets give different code when a later line
  calls through a vtable: with them the subtraction is finished before the next
  object's vtable is loaded, without them the load comes first. This was all that
  `PickNearbyReferences` needed, after about 600 other variants.
- **Follow every early jump to its target before trying registers.** In
  `AIPackage::ChooseRandomTarget` (0x005330a0) the `je` at the top lands in the middle
  of what looked like one block, right after an `add esp,8`. The condition ended there,
  and the rest of the "block" ran in both cases. Four saved registers against three was
  only the result of that.
- **A second test of a pointer that was just tested** leaves no code but keeps the
  object it came from in use a little longer, so the pointer cannot take over that
  object's register: `if (!p->m_pX) return 0; X* pX = p->m_pX; if (!pX) return 0;`. In
  an inlined helper it shows only in the callers: `GetModelDepth` (0x0053b440) matches
  with and without it, `GetDistanceToActorBounds` (0x0053add0) only with it.
- **Two calls in one helper that fill different stack points** return their points by
  value. Out of line the two temporaries share a slot and look like one local
  (`GetModelDepth` again).
- **The order of two independent lines at the top** can decide the stack slots much
  further down. In `CanSee` the second point is copied before the first one is
  raised; the other order moves the outer loop counter by one slot.
- **A member that is expanded in one file and called in another** is declared in
  the header without a body and defined in the file that expands it, before its
  callers (`ActiveMagicEffect::CopyFrom`, `NodeProperties::DetachProperty`).
- **A field read again that VC6 could have kept** was reached through another
  expression. `pPlanner->m_pMobileActor->IsActiveInline()` followed by tests on a
  local `pMobile` loads the actor's flags twice; through `pMobile` throughout, VC6
  keeps them in a register, and every register after that changes
  (`FillProcessLists`).
- **A result that ends up in `eax` on every path** comes from a `return` in each
  branch. One `pData` for all branches keeps it in `esi` or `edi`
  (`PooledList::Remove`, seen where it is inlined).
- **A function that fills a point for its caller** and takes the integers from last
  to first is `pResult->NiPoint3::NiPoint3((float)x, (float)y, (float)z); return
  pResult;`. Returning a point by value goes through a temporary
  (`PathGridNode::GetPosition`).

## `#include <new>` makes `delete` unable to throw

The standard `<new>` (any STL header includes it) declares `operator delete`
with `throw()`. After a `new T(...)` whose only later calls are `delete`s, VC6
then leaves out the store that puts the exception state back to -1, and joins
the "allocation failed" path directly to the code that handles a null result.
Without the header there is a `mov [esp+N],-1` and a second test. So when the
only difference is such a missing state store, try the include before anything
else (`WaterController::CreateSquare`, 0x0051d470). It changes the size of
destructors too, where a `delete` comes before the members are let go.

## Arrays of a class with a constructor

- To see whether a function is only short of inline calls, add calls of an empty
  inline function at its end, one at a time. If the bytes become right at some
  number, look for that many real helpers: an existing getter (`GetRenderer()`),
  or a pair like `LockLoadScreenMovie()`/`UnlockLoadScreenMovie()`
  (`WorldControllerRenderTarget::Draw`). Never keep the empty calls.
- An `IsKindOf` result that is turned into a pointer without a branch
  (`neg al; sbb eax,eax; and eax,esi`) is an inline cast whose result goes into a
  named local before it is passed on (`DetachScene`).
- `new T[n]` where every constructor argument has a default becomes a loop that
  pushes the defaults, not a call of the vector constructor helper. The
  constructor in the loop is a nested inline site, so it gets only a share of the
  budget: with enough inline calls later in the function it stays a call
  (`PackedColor` in `CreateSquare`).
- Setters count as such later calls. When the original calls a flag helper or a
  destructor that yours inlines, use the class's setters (`SetTime`, `SetValue`,
  `SetPhase`...) in place of plain field writes: `WaterController::CreateRipples`
  (0x0051c9a0) went from 2437 to its 2278 bytes with no other change than that
  and one more level inside `SetTimingType`.
- An `x <= 0` test of an unsigned value compiles to `test`/`ja`, where `x < 1`
  gives `cmp 1`/`jae` and `x == 0` gives `jne`.

## Calls after a site decide whether it is inlined

`MobileActor::HitStunTestAndReportCrime` (0x00557840) inlines the first of three
identical searches completely, but calls `IsActive` in the other two. It also calls
`_Eos` in a string assignment and `_Construct` in a `push_back`, and inlines the rest
of both. What a site may use depends on how many inline sites come after it:

- Small accessors compile to the same instructions as the field, but each one is a
  site. More of them *after* a call make the compiler stop earlier inside it. More of
  them before it, in another branch, changed nothing here.
- Only sites in the function's own body counted. One helper that calls two others was
  one site at that point, so two helpers in a row did what a nested pair did not.
- To find the number, put calls of an empty inline function at a few places in a scratch
  copy and try every count. Then use real accessors at those places and remove the
  empty ones. Look at which calls remain, not at the byte count.

`if (IsNPC(kCrime.m_pVictim))` straight after `kCrime.m_pVictim = this` tests `this`, but
the store stays before the `cmp`. With `if (IsNPC(this))` the `cmp` moves above it.

## Maps in ordinary code

- **Include `game/tree_map.h` in place of `<map>`.** The game's `<xtree>` was a
  later version than Visual C++ 6's own: its trees take the library lock only when
  they are made or destroyed. Without the lock lines `_Tree::find`, `lower_bound`,
  `_Lbound` and the iterators' `_Inc` all come out exact, and `find` is a call in its
  callers as in the original (0x00456290, 0x00456a10, 0x004571e0). `erase`,
  the constructor and the destructor differ in more than the lock in that version.
  `insert` comes out exact from the plain `<map>` (0x00455b80, 0x00456300, 0x00456ad0).
- **A walk that starts after the entry found** is `while (++it != map.end())`: the end
  is read before the step. `for (++it; it != map.end(); ++it)` reads it after.
- **`fld [value]` and then `fdivr [constant]`** is a division by a named local:
  `float fTimescale = ...; f(3600.0f / fTimescale);`. In one expression the constant is
  loaded first (`MagicInstanceController::ProcessHour`, 0x00455240).
- **The first node read once in each branch** (`if (!uiPrevious) pNode = first; else {
  loop }`) is two assignments in the source; one before the `if` is not split
  (`GetSerialForTarget`, 0x004555b0).

## Four copies of one helper, inlined to different depths

`MobileActor::CombatWeaponStrike` (0x00556f40) has two pairs of loops over an actor's
friends. The first of each pair inlines `IsActive`, the second calls it.

- That is not two helpers. It comes from the number of inline sites after the loops,
  and the pattern changes with every one or two: 23 sites, 26 and 27 gave three
  different patterns. Try every count, and compare the order of the calls. Their number
  alone does not tell a right pattern from a wrong one.
- The sites were ordinary accessors in the second half of the function: `GetReference()`
  and `GetBaseObject()` for names and sounds, the audio controller, the test for combat
  statistics.
- With the right pattern, the target still lost its register to the saved list cursors.
  `ActorTypeOf(pTarget)` for `pTarget->m_cActorType` kept it in `ebp` through the whole
  function. An inlined accessor's parameter counts as more uses of the argument.
- `return Contains(p) ? true : false;` leaves `setne` and a test after inlining.
  `if (Contains(p)) return true; return false;` jumps straight to each result.

## What Service Pack 5 changes

The project builds with Service Pack 5 (see `toolchain.md`). Notes written before
December 2026 were tested with the original release, which differs in these ways:

- An iterator that a call returns through a hidden pointer is read from the caller's
  own copy (`mov eax,[esp+N]`); the release compiler reads it through the pointer
  (`mov eax,[eax]`): `RetireMagicCastedByActor` (0x00454ec0), `ClearSpellEffect`
  (0x004556c0), `GetSerialForItem` (0x004554e0).
- `cmp eax,[edi+0xc]` for a loop's end; the release compiler loads the end into a
  register first: `ProcessInstances` (0x00455290).
- `eax`, `ecx` and `edx` rotated, or two saved registers swapped, in code that is
  otherwise the same: `AIPackageTravel::Update` (0x005349b0), `AIPath::Follow`
  (0x00546370), `Element::RemoveProperty` (0x00582a70).
- The stack is cleaned up after each call of a run of calls; the release compiler
  joins the cleanups: `UI_OpenMapMenu` (0x005e95a0).

A parked function whose note names one of these is worth another try.

- **Every inline function that returns a value moves the next scratch register on by
  one** (`eax`, `ecx`, `edx`, `eax`...). A block that is right except that these
  three are rotated has an accessor too many or too few before it. A setter, or an
  accessor that only returns a global, does not count.
- **In `[base+index]` the operand whose variable was used first becomes the index.**
  A pointer declared and set at the top of the function gives `[eax+edi]` where one
  declared next to the loop gives `[edi+eax]` (`executeScriptOpCode`, 0x00505770).

- **A result that gets its own local is used up before the next argument is pushed.**
  `f(p->Get(id), 0)` pushes the 0 before the inner call. With `Element* pPane =
  p->Get(id); f(pPane, 0);` it is pushed after it, and the inner call's stack is
  cleaned up on its own (`UI_OpenTopicMenu`, 0x00635fa0; `UI_SaveLastMenu`,
  0x005f4830). A local for the object at the start of a pointer chain can also decide
  which saved registers the rest of the function gets (`CollectTopics`, 0x004b2f00).
- **Write "remember the old value, then set the new one" as one small method.** With the
  two stores in the caller, the old and new value are loaded in the wrong order
  (`RenderStateCache::SetRenderState`, 0x0065ed60).
- **Bytes that differ while the instructions look the same are a wrong constant.** The
  comparison lists it as `literal-bad`: `UI_OpenRestMenu` (0x00610170) tested the
  character generation state for 0 instead of -1.

## Lessons from the dialogue menu

- **Small inline property setters keep `vector::insert` a call.** With
  `PropertyValue kValue; kValue.m_iInteger = iValue; pElement->SetProperty(id, kValue, 1)`
  in an inline helper, each use is one more inline site in the budget, and
  `mov eax,imm / push eax` comes out as in the original
  (`UI_AddDialogueTopic`, 0x005bed90).
- **An early `return true` has its own `mov al,1 / ret` only if it is the only one.**
  When the original leaves early at the top and later paths share the end, write the
  rest as `if (!Refused()) { ... } return true;`. A second `return true` in the middle
  merges them (`UI_DialogueBarterClick`, 0x005befd0).
- **A colour stored before or after the next id is loaded.** `fstp` ahead of the id
  needs a float local (`float fGreen = UI_GetColorGreen(...); kGreen.m_fFloat =
  fGreen;`); assigned directly, it comes after. One function can mix both
  (`UI_BuildDialogMenu`, 0x005bdd90).
- **`c > '/' && c <= '9'`** gives `cmp al,2Fh / jle`; `c >= '0'` gives `cmp al,30h / jl`
  (`UI_AddDialogueChoices`, 0x005bff00).
- **`while (true)` with a `break` in the middle keeps the jump back to the top.**
  `for (;;)` and a condition in the loop head are rotated.
- **A size mismatch where every byte agrees** can be the function index: a function
  with an early return may be listed as two. Look for an entry that starts right after
  a `ret` and uses registers it never sets.

## A flag that only some cases set, tested after the switch

`ActorAnimationController::SwingAnimationStateMachine` (0x005415f0) seems to jump from
two cases into the middle of a third, with that case's `else` part behind the whole
switch. The source is plain:

```cpp
int iFollow = 0;
switch (type) {
case 1: iFollow = 11; break;
case 2: iFollow = 22; break;
case 4: ...; break;
}
if (iFollow) { ... }
```

No `test` remains, because every case leaves with a known value and jumps to its side
of the `if`. The initial 0 is not stored either. `goto` into a case gave a different
block order.

Also there:

- `fTiming += pWorld->GetDeltaTime()` loads the delta first, `fTiming +=
  pWorld->m_fDeltaTime` loads `fTiming` first.
- `IsNearZero` with `if (f > 0.0f) return f < e; return -f < e;` compares each sign
  separately. `(f > 0.0f ? f : -f) < e` joins the two before one comparison.

## Lessons from the quest list

- **`mov eax,[p]; mov eax,[eax+N]; mov ecx,eax`** for a member reached through
  another object: the first step was an accessor or a local
  (`g_pDataHandler->GetNonDynamicData()->m_pDialogues`). The plain chain loads `ecx`
  directly (`QuestList::QuestList`, 0x00431fc0).
- **Accessors inside a loop's test move the saved registers.** `pNode->GetData()` and
  `pQuest->GetQuestName()` instead of the fields fixed swapped `ebx`, `ebp` and `edi` in
  `QuestList::FindQuest` (0x00432300) and `SortByName` (0x00432280).
- **A constructor that never stores a vtable pointer after the base's** has a member at
  +0, not a base class: `QuestList` holds its `IteratedList`.
- **Counters cleared between `new` and the copy** (`xor ebx,ebx` amid an inline
  `strcpy`) are initialised between those two statements. Moved to the top or below,
  they change which variable gets a register for the whole function
  (`QuestList::RebuildFromJournal`, 0x00432430).

## Lessons from the model loader

- **The type of a map's constructor decides the unwinding steps.** A constructor in a
  class derived from `NiTMapBase` that allocates the table adds a step for the base
  class (`mov byte ptr [esp+N],1`); the original has none, so the table is allocated in
  `NiTMapBase`'s own constructor (`MeshData::MeshData`, 0x004edd20).
- **Going through a map uses a local for the next bucket.** `Item* pkNext =
  table[i]; if (pkNext) { pkItem = pkNext; return; }` gives `mov eax,edx / jmp`;
  assigning `pkItem` in the loop gives a shorter function (`MeshData::ReleaseMesh`,
  0x004ee5b0).
- **One result from two paths: `if (found) count++; else p = new ...; return p;`**
  keeps the pointer in a register. An early return for the first path keeps it on the
  stack (`MeshData::LoadKeyframes`, 0x004ee200).

## Lessons from the input controller

- **Two results, then a store, then the return: use `if`/`else` on a local.**
  `if (x & 0x80) r = 1; else r = 2; *p = v; return r;` starts the test before the store.
  `*p = v; return (x & 0x80) ? 1 : 2;` stores first, and so does a `?:` in the local
  (`InputController::ReadButtonPressed`, 0x00406950).
- **Offsets kept whole after `add ecx,eax`** (`[ecx+edx+60h]` and `[ecx+edx+0B0h]`): the
  source has one pointer per member of the array element, set before the other locals.
  A single pointer to the element folds its offset into the register
  (`InputController::TestJoystickButton`, 0x004067f0).
- **`else` after a `return` can matter.** In `if (a == b) { return 1; } else { switch ... }`
  the `else` decides which of several equal `return 1` tails the jumps share
  (`InputController::TestBinding`, 0x00406dc0).
- **A vtable load after the stores that fill an argument struct**: the inline helper takes
  the index and reads the pointer itself. Passing the pointer loads the vtable before
  the stores (`EnumJoystickCallback`, 0x00407010).
- **Tails merge into the first copy or the last.** `break` to one shared `return` merged
  backwards as in the original; a `return` in every case merged forwards
  (`InputController::GetBindingName`, 0x00407260).
- **An `out` parameter copied to a second local** right after the call (`pDevice =
  pCreated;`) keeps the pointer in a register; the variable itself is reloaded on each use.

## Lessons from the world controller

- **`and reg,0FFh` on whole ints that were all loaded first**: the ints are copied to
  locals and passed to an inline helper that takes `unsigned char`. Without the locals
  VC6 loads single bytes; with `& 0xFF` written out it folds the mask of the first one
  into the `or` (`WorldController::ApplyEffectTexture`, 0x00410a70).
- **`fcos` in both branches instead of once before the test**: the two expressions differ
  in type, one with `(float)cos(x)` and one with `cos(x)`. Equal ones are hoisted
  (`WorldController::SetViewWidth`, 0x0040f2a0).
- **A useless `fxch / fxch` before `fdivp`**: the int was first converted to a `float`
  local, and the divisor is `(float)sin(x)` (same function).
- **`fsub st,st(1); fst [x]; fmul` straight after each other**: the value is loaded into a
  local and subtracted from in a second statement (`f = p->y; f -= g;`). In one
  expression the `fmul` is scheduled later (`WorldController::CreateFilters`, 0x00411400).
- **The register of a first float argument (`eax` or `edx`)** changed when the values
  before it were read through inline getters instead of the fields (same function).
- **`mov edi,[m]; test edi; je; mov ecx,edi; call Shutdown; push edi; call delete`** is
  `delete m;` with an inline destructor that calls `Shutdown`, not a written-out test
  (`WorldController::InitializeAudio`, 0x0040e6d0).
- **An `IsKindOf` that is called although others in the function are inlined** sits inside
  another inline function, a cast helper; the calls written directly in the function are
  inlined (`WorldController::SetVertexColors`, 0x0040fcd0).
- **A second `jbe` right after the loop's own test** is a bounds check inside the element
  getter, merged with the test on every later pass (same function).

## Lessons from the landscape

- **A named `const float` is a variable to the front end.** In `fCellX + CELL_SIZE` it
  is loaded first and `fCellX` is added to it; a literal, or a `#define`, is the
  memory operand of the addition as in the original (`Landscape::FindPoint`,
  0x004cc750). Division by one is an `fdiv`; for `fmul` write the reciprocal
  (`Landscape::GetHeightAt`, 0x004cd0a0).
- **The order of the two loads of a sum.** Swapping `a + b` often changes nothing.
  Giving the sum, or one of its operands, a local does (`FindPoint`).
- **A vector copied to the stack field by field, for a parameter passed by value,** is
  a converting constructor: the array holds `NiPoint3` and the parameter is a `Vector3`
  (`CreateDefaultSquares`, 0x004cbc50).
- **Three products stored before three sums** are a colour of their own, a local in
  each branch (`Landscape::DrawOnWorldMap`, 0x004ce800).

## Lessons from MagicSourceInstance::Process

What brought a 6,615-byte function from 6,610 bytes with 160 differences to
exact (0x00514380). One wrong spot far down moved registers and stack slots
everywhere, so look at the structure with registers and slots masked first.

- **An expression written straight into nested `max(min(...))`** is evaluated
  again each time the macro mentions it, and those extra uses decide the base of
  a strength-reduced loop pointer (here `&pEffects[i].m_iDuration`) and which
  variables get registers in the whole function. A local for the expression
  gave the wrong ones.
- **`a() == b()` calls `b` first.** Where the original calls `a` first, the test
  is an inlined `bool IsX(p) { if (p == b()) return true; return false; }`. With
  `return p == b();` a `sete` stays behind, also when it returns an int.
- **A byte field read again rather than kept in a register** came from an
  inlined getter that returns it as an int.
- **An inlined getter for a call's argument** (`pSkill->GetSkill()`) takes one
  more scratch register, which turns the `eax, ecx, edx` rotation for all the
  code after it. When only that rotation is off, look at the last call before it.
- **An inlined call with its own arguments** loads them before the call that
  gives its object: `RemoveActiveEffect(GetMobile(), m_uiSerial, i)` against
  `GetMobile()->m_kList.RemoveBySerial(m_uiSerial, i)`.
- **A colour or point divided by an operator**: a const member `operator/` makes
  its result in the argument's place; a free function builds it first and copies.
- **`c ? A : B` for a message id one apart** becomes `setcc` and an add. Two
  whole calls in an `if`/`else` give the two pushes and share the rest.

## Lessons from the spell and magic effect records (round 233)

- **An exit written `return 100.0f;` in several places**: those that jump to one
  shared copy at the end came from nested conditions falling through to a single
  last `return`; an early `return` leaves its own copy (Spell::CalculateCastChance).
- **A pointer into the object taken before the first tests**
  (`unsigned char* pucSkills = pNPC->m_aucSkills;`) makes the parameter load
  early, ahead of the exits that don't need it.
- **An existing getter for one read** (`pFile->GetChunkSize()`) can settle which
  scratch registers every later `case` uses.
- **Shared headers can move a function that never uses what was added.**
  BodyPart::CreateNode changes with the number of declarations in
  magic_effect.h: four anonymous unions there cost it 4 bytes. Only the full
  build shows this.
  It goes by the total number of symbols, in bands: `SpellEffectOpen` (0x0045fb40)
  swaps two loads with 2 to 16 more methods declared in mobile.h, and matches
  with 0, 1, 24 or 32. A declaration, a parameter and an inline body each count, so
  a new getter can be paid for by moving the body of a method with one user into
  that user's file (`SetLastCollidePointZ`).

## Lessons from the magic instance controller (round 234)

- **`map.insert(std::make_pair(key, value))` reads both values before it stores
  either;** `map.insert(value_type(key, value))` stores each as it is read
  (`MagicInstanceController::AddInstance`, 0x004546c0).
- **One more inline call can push a later one out of line.** `list.insert(list.end(), x)`
  leaves room for the node to be built in place where `push_back(x)`, one level deeper,
  ends in calls. Moving a block out of an inline helper into the function does the same.
- **In a function with an unwind frame the last inlined call that has an object in
  memory does not share its stack slot with the ones before it.** A frame that is too
  big by exactly that object means a later object was built by a constructor too:
  `ActiveMagicEffect(uiSerial)` brought `ActivateSpell` (0x00454a60) from 0x60 to 0x50.
- **`&pArray[i]` written twice,** once for the pointer that is kept and once for the first
  call, keeps the loop on the element's own address. Written once, the compiler steps
  a pointer to the first field used.
- **A small helper for one of two loops that are alike** explains why `begin()` is called in
  one and built in in the other (`RetireMagicBySerial`, 0x00455070).
- **`fild qword` of a masked value** is an unsigned one: `(iRed & 0xFFu) * fScale`. With
  `& 0xFF`, or through `unsigned char`, it is a `fild dword` (`SpellEffectLight`,
  0x00460ed0).
- **`and eax,0xffff` at the end of a function** whose last store was a `short` is a return
  value: `m_usChargeCost = ...; return m_usChargeCost;` in a function that returns `int`.

## Lessons from maintenance round 235

- **An inline helper for a plain comparison costs registers.** `Same(a(), b())` around
  `a() == b()` gives the same calls in the same order but keeps its two parameters as
  extra variables, so `esi`, `edi` and `ebx` move elsewhere in the function. The plain
  comparison matched five spell effects at once (`SpellEffectDamageAttribute`,
  0x00460040, and its neighbours).
- **Check the constants before the registers.** Two functions from one macro had each
  other's addresses, so every retry compared them with the wrong original. The pushed
  arguments (resistance 2 or none, increase or decrease) show which is which.
- **Bit 0 as a `bool`:** `if (m_uiFlags & 1) return true; return false;` is
  `mov eax,[..]; and al,1`. `return m_uiFlags & 1;`, with or without `!= 0`, is
  `and eax,1` (`Misc::IsKey`, 0x004a68c0).
- **`a && b` or `a || b` as a `bool` value is made in all of `eax`** (`xor eax,eax` or
  `mov eax,1`), so a function that ends that way can still return `bool`; the caller's
  `test al,al` tells (`UI_IsMenuVisible`, 0x005953b0). `bChanged |= a || b || c;` gives
  `or cl,al` after it (`Element::UpdateClipRectTree`, 0x00586c00).
- **`pInfo = 0` before a search loop keeps the null test after it.** Without the
  initialiser VC6 knows the pointer is null when the loop runs out and returns straight
  away (`MobileActor::StartDialogue`, 0x00529260).
- **A named `PropertyKey` for the id** moves the address of the result from `edx` to `ecx`
  (`TES3_alchemySkillRoll`, 0x0059d610).

## Lessons from round 236

- **A destructor of a global that tests and sets a bit first** (`mov cl,[guard]; test al,cl;
  jne`) belongs to a static member of a class. A plain or `static` global of the same type has
  no guard (`HandVFXQueues`, 0x00511f30).
- **A new name in a shared header can change functions that never use it.** One method in
  `data_handler.h` and 25 enumerators in `game_setting_ids.h` together moved
  `BodyPart::CreateNode` (0x004a1760) and `UI_EquipInventoryTileToPlayer` (0x005ce130);
  either one alone did not. Includes do the same: two effects that matched inside
  `spell_effects.cpp` needed headers that broke 23 others there, so they have their own files.
- **A point declared first and assigned from a temporary** (`NiPoint3 kFall; kFall =
  NiPoint3(..);`) sets the order of the additions after it (`SpellEffectSlowFall`,
  0x0045f840). Built in its declaration, the two sides of each `fadd` change places.
- **`fld; fstp` for copying one float** is a getter that returns it; a plain copy goes
  through an integer register.
- **Step a pointer in the `for`** (`i++, pEffect++`) to keep the base at offset 0. An index,
  or a pointer made in the loop, makes VC6 take a field in the middle as the base
  (`Enchantment::DescribeEffects`, 0x004ab5b0).
- **Two early returns with the same body** are merged, but still choose other registers than
  one condition with `||` (`CheckResist`, 0x00517e40).
- **A debug line fetches its buffer first:** `char* pcText = Get(); sprintf(pcText, ..)`,
  with a variable of its own for each message.
- **`if (p) { if (p->A()) x; else y; } else x;`** has two copies of `x` that are merged
  differently from `if (p && !p->A()) y; else x;` (`ShowHandVFX`, 0x00512c10).

## Lessons from round 237 (the record database)

- **A `shr` for the last byte where the others use `sar`** (`sar ecx,8`, `sar ecx,10h`, `shr
  eax,18h`) is masking before shifting: `(iTag & 0xFF00) >> 8`, ..., `(iTag & 0xFF000000) >> 24`.
  The last mask is an unsigned constant, so only that shift is unsigned; the masks themselves
  leave no code (`NonDynamicData::OutputObjCounts`).
- **`cmp byte ptr [edi],0` before a loop that then loads the same byte again** is an index loop
  (`pcName[i]`), not a stepped pointer: with `*pcName++` VC6 keeps the character in a register
  (`CreateSaveFileName`).
- **Two result buffers in the wrong stack order**: VC6 orders two locals of the same size by
  itself, and swapping their declarations changes nothing. An array of two fixes the order
  (`NonDynamicData::PlaceReference`).
- **Write the last field through the same pointer as the others.** With the placement pointer
  used for the position too (`pPlacement->m_kPosition`), the reference and the placement swap
  registers into place (`NonDynamicData::CreateReference`).
- **A search that ends when a round finds nothing** (`mov eax,[count]; test; jne top` and a second
  test at the top) is `int iCells = 1; while (iCells && iMaxDistance)`; a `break` at the end of
  the loop gives another layout (`NonDynamicData::FindNearestMarker`).
- **Delete from a list and report when it was not there**: an inline helper that returns true or
  false. A flag or a test of the loop pointer after the loop keeps one register too many
  (`NonDynamicData::BuildFileList`).
- **A function-local static whose destructor stub is already registered** in a generated file:
  move the stub's registration to the unit with the static, under its `_$E<n>` name.
- **`tes3_file.h`, `debug.h` and `game_setting_ids.h` are as sensitive as `data_handler.h`**: two
  or three new names in them changed `BodyPart::CreateNode` and `SpellEffectOpen`. Names that one
  file needs are declared in that file.

## Lessons from round 238 (loading and saving)

- **A run of calls that each clean up the stack** (`add esp,4` after every call instead of one
  for all) can mean that the function takes `...`: with `LogProgramFlow(const char*, ...)` the
  whole of `NonDynamicData::WriteRecords` fell into place. Look at the called function for
  `vsprintf`.
- **Registers used in an odd order around a call through a stand-in**: check the calling
  convention first. `LoadGameInGame` declared `__stdcall` hid that it is a method, and
  `UI_OnDeathMessageAnswer` (0x005fb5c0), parked for that, matched once it was called as one.
- **A `static` file variable is not the same as a global.** No other file can change it, so
  VC6 keeps it in a register over calls. All functions that use such a variable belong in one
  file: `ConstructObject` and `LoadRecords` share `s_pLoadingCell`.
- **The first function of a file gets its ending copied to an early `return`**; with any function
  before it the returns share one ending (`LoadGameInGame`, `LoadGameMainMenu`).
  The cases of a `switch` do the same: `CalculateBarterItemValue` (0x005a46e0) came out 36 bytes too
  long as the first function of its file, with the scaling written out in three cases.
- **`mov ecx, eax; cmp ecx, 0BF800000h` is a float compared with -1.0**, not an integer: write
  `m_fCharge != -1.0f`. Comparing the bits of the same field through its integer or pointer member
  leaves out the copy and picks another register (`CalculateBarterItemValue`).
- **Step to the next node on both ways out of a loop body.** `if (!changed) { p = Next(p);
  continue; } ...; p = Next(p);` is merged into the same code as a `for`, but the node is used
  more often and gets its register first (the cells in `WriteRecords`).
- **One variable for the parts that play the same role** (`pBorder` for every bordered frame in
  `UI_BuildMultiMenu`), when the code is right but the stack slots are not. A variable keeps one slot
  for its whole life; with a variable per frame, each got a slot of its own or an argument's.
- **One variable for a value that is computed again and again** (`iPercent` for the loading bar)
  gets the first stack slot; a new one in each inline copy goes behind the others.
- **The depth of an inline getter decides the order of a long sum.** `GetGlobalCount(this)`, which
  calls `GetCount(m_pGlobals)`, is added after the plain `GetCount` calls. The order of the terms
  in the source and splitting the sum into statements changed nothing.
- **Clear a member list through a helper that takes the pointer by reference**
  (`IteratedList*& rpList`) when the original loads the member again for each node; by value it
  stays in a register (`DataLoader::Clear`).
- **How deep a helper is nested decides which calls stay calls.** If a small function that should
  be called is inlined, put the lines around it in a named helper (`DataLoader::Clear`,
  `DataLoader::LoadBaseAnimations`).
- **`NiPoint3 kPoint; kPoint = x;` is not `NiPoint3 kPoint = x;`**: the first keeps the point in
  memory (`LoadActiveFiles`, `LoadGameInGame`).
- **A float copied with `fld`/`fstp` instead of an integer register** has a float local or an
  inline setter in between (`fHoursRemaining` in `WriteRecords`, `SetEntry` for a matrix).

## Lessons from round 239 (maintenance)

- **A parked function may be matched already, under its real name.** Look its address up in
  `build/units.json` and the headers before working on it; four were old copies with invented
  classes.
- **Several small classes with a list at the same offset can be one class.** Six stand-ins turned
  out to be `ShadowEntry` and `ShadowVolume`; as one file with the real classes, eight more
  functions matched, most at the first try. The vtable names a class's methods: slots 2 to 7 of
  the table with `Read` and `Write` gave the whole of `DiskFile`.
- **A named local for a value that goes straight into a call** can decide the order inside a later
  loop: the list pane in `UI_ShowSkillServiceList`.
- **A local array belongs at the start of the loop body**, not in the `if` that uses it, when the
  original loads the source pointer again for the second element (`Creature::SaveRecordSpecific`).
- **Three shorts copied through a helper that takes pointers** (`CopyDirection`) and three copied
  as array members give the same loads and stores, but move the start of the function
  (`ActionData`).
- **When a tree's `_Min` should be a call and is inlined**, an inline helper that takes the map's
  entry (`GetCaster(*it)`) uses up what is needed of the inline budget
  (`GetSerialForReference`). A helper that takes the iterator does not. In a destructor, a getter
  for a member did the same (`~ShadowEntry`).
- **An early return instead of a block** (`if (!bFound) { flag = false; return; }`) keeps one
  shared ending, where the block gave two (`ShadowEntry::UpdateNode`).
- **`if (p) return IsExactly(p, k); return false;` keeps the `sete`/`test`** that `p && IsExactly(p,
  k)` drops (`ShadowEntry::AddVolume`).
- **A change that fixes the registers but moves a jump target is wrong.** Look at the last byte
  before believing it: `UI_OpenDialogueMenu` was one byte off with a call in the wrong block.
- **A new function with parameters in `spell_effects.h` changes `SpellEffectOpen`**: declare it
  where it is used.

## Lessons from round 240

- **A "constructor" that does not return `this`** is a `Set` method that an inline constructor
  calls (`FileNameHash::Set`).
- **`do { p = next(); if (p) { ... } } while (p);`** gives a loop with its call at the top and one
  `jmp` back to it (the `fgets` loop of `OpenArchives`).
- **`while (p) { ...; p = p->m_pNext; if (!p) break; }`** gives the `test; je out; jmp body` ending
  that the loop without the `break` lacks (`ArchiveList::DropFile`).
- **One result variable, set in nested `if`s, and one `return`** gives the shared zero register;
  early returns do not (`OpenAssetFile`). `ResolveAssetPath` was four bytes and a block order off
  as an endless loop with `break`s and exact as `do { ... } while (iPlace == ASSET_NOT_FOUND)`.
- **Two `sprintf` calls in an `if`/`else`, not one with `?:` for an argument**, when the original
  pushes the argument in two places and joins before the next push (`GetSplitModelPath`).
- **A shift count computed twice** comes from writing the shift in both branches:
  `c ? (a + 0x20) << s : a << s`.
- **A name getter that can return null** (`m_pcNames ? m_pcNames + offset : 0`) leaves a second null
  test after inlining (`TES3Archive::GetFileName`).
- **A destructor with no exception frame although it calls `delete`**: include `<new>`, which
  declares `operator delete` as `throw()` (`~AnimationGroup`).
- **Copy a minimum into a variable and correct it** (`kept = old; if (kept > count) kept = count;`):
  `?:` inside the `memcpy` argument drops the second register (`SetSoundGenCount`).
- **`mov ecx, len; add ecx, p` before a `strcpy`** comes from `?:` with the whole pointer in both
  branches (`b ? p + strlen("A") : p + strlen("B")`), not from `p + strlen(b ? "A" : "B")`
  (`CreateAnimationGroups`).
- **A helper with a `return f(x, i);` in its loop and a `return f(0, i);` after it** pushes the
  arguments twice and shares the call; one `f(Find(), i)` joins before the pushes.
- **The place of a variable on the stack depends on how often it is used**, counted more in loops,
  not on where it is declared. When only the offsets differ, look for a use too many or too few.

## Lessons from round 241

- **An inline setter for the last store of a block** (`p->SetWorldSpellRoot(pRoot)`, not
  `p->m_pWorldSpellRoot = pRoot`) moved the registers of the pointer loads *after* the block one
  step on (`ResetAlteredStuff`, where only three loads differed).
- **`cmp eax` against several constants after one call to a type getter**: read the type into a
  local in an inline test (`HasInventory`). `a.Get() == X || a.Get() == Y` calls it every time.
- **`mov al, [p]; and al, bl; mov [p], al` with 0xDF in `bl`** is a byte-wide `&= ~0x20`; the same on
  the whole flags word uses 32-bit registers.
- **A float argument that also gets a stack slot** came from an inline getter (`GetDeltaTime()`).
- **Several early `return`s, not one nested `if`**, choose which saved registers are pushed late
  (`DrawUnsavedMapParts`).
- **A temporary used once is computed at its use, unless another expression with a call comes
  after it**: read both whole coordinates first, then make the floats (`DrawTravelLine`).
- **`f = a; f += b; f += c;`** keeps the integer loads in that order; one sum does not
  (`DrawCellMapImage`).
- **An inline test on an array takes the array and the index**; a pointer to the element gives it a
  register of its own (`IsSeaColor`).
- **Call the second factor first through a local**: `float b = base->GetScale(); fabs(r->GetScale() * b)`
  (`InitializeReferences`).
- **New names in `object_type.h` and `texture.h` change `BodyPart::CreateNode`**, as in
  `data_handler.h`: the tags of records without references are in `record_type.h`.
- **`bad (original points to 0x006e9a00)` on a log call** means the empty `DebugTrace`, not
  `LogProgramFlow`.

## Lessons from round 242 (the land)

- **A counted pointer's destructor written `if (m_pObject != 0)`** uses more of the inlining budget
  than `if (m_pObject)`. With it the destructors of the later items become calls (`LoadTexture`,
  `UnloadTexture`, `ReleaseTextures`). Test this when only the calls of a small destructor are wrong.
- **One more level of small inline function changes which calls are expanded**, without any other
  trace: `RemoveProperty` calling `RemoveFrom(list, property)` made `RefreshTextures` call the
  `NiPointer` constructor. Getters used *after* the place count too (`GetDefaultTexture()`).
- **A sum gets its operand order from the variable that holds it**: `kSquare = Sum(a, b); kInto =
  Sum(kSquare, c);` loads `a` first; `k = Sum(a, b); k = Sum(k, c);` loads `b.x` first
  (`RefreshTextures`).
- **`g_p->GetA()->GetB()` with both getters inline** gives `mov eax, [g]; mov eax, [eax]; mov eax,
  [eax+n]`; with the fields written out the last load goes to another register.
- **The same getter chain written twice in one call** keeps the two values apart; a local for the
  common part joins them (the map's pixels and their size in `Landscape::LoadObjectSpecific`).
- **Early `return` blocks that are joined although the original keeps them apart**: again only the
  function's place at the top of its file (`LoadSquares`).
- **`p ? Cast(p) : 0` at the call**, not a null test in the cast helper, when the original tests
  before the pushes (`LoadTexture`).
- **`if (f & 2) return true; return false;` as the last test** ends in `shr al, 1; and al, 1`
  (`HasData`).
- **`if (x % 2 ^ y % 2)`** gives `xor; je`; `!=` gives a compare (`CreateLandGeometry`).
- **`memset(&field, 0, sizeof(field))` on four bytes** gives `lea eax; mov [eax], 0` (the
  constructor of `Landscape`).
- **A `static` array growth function can be a call in one function and expanded in the next**:
  declare it and give the header an inline copy for the second (`SetAtGrow`, `GrowAndSetAt`).

## Lessons from maintenance round 243

- **A cast result tested again right after `and eax, esi; mov edi, eax`** (`test edi, edi; je`) comes
  from `AsNode(p)`, whose own null test adds a second way into the variable. When the null test before
  it jumps past everything, the first `if` holds only its one statement and the cast stands after it:
  `if (p) p->SetMode(i); NiNode* n = AsNode(p); if (n) ...` (`SetPropagationModeOfAll`).
- **Search the game for the odd instruction sequence** and read how a matched function with the same
  one is written, before trying forms: that gave `SetPropagationModeOfAll` in one step.
- **Local stand-in classes can be replaced by the real ones**: calls through the real classes, virtual
  ones too, gave the same code in every menu file of this round.
- **`PropertyList::GetCount` in `node_properties.h` changes `BodyPart::CreateNode`**, like new names in
  `data_handler.h` do.
- **Take the names of settings from the table in the game**, not from what a number seems to mean:
  0x2D4 to 0x2D6 are `sXStrafe`, `sStrafe` and `sTurn`.
## An array element read twice shares its index's register

`mov ecx,[eax+ecx*4+0Ch]; test ecx,ecx; je` puts an element that is only tested into the
register that held its index. An expression used once is a temporary, and VC6 gives it a new
register (`edx`) while the index is still held. An expression that the source has twice is
kept like a variable, and may take the index's register, even when the second read is folded
away and leaves no code:

```cpp
if (iCount && iCurrent != -1 && m_apItems[iCurrent]) return m_apItems[iCurrent];
return 0;
```

A named local, getters for the fields, a `bool` result and the order of the headers all
kept `edx` (`ShareFriends`, 0x005648e0).
## Lessons from the dialogue conditions

- **A load whose value is never used can be a switch whose cases all do the same.**
  `switch (p->GetType()) { case 7: ... case 12: delete p; break; default: delete p; }`
  leaves only `mov eax,[esi]` before one `push esi; call`: the comparisons go when the
  cases are merged, the load of the type stays. An empty switch, or an `if`/`else` with
  the same two deletes, does not give it (`DialogueInfo::RemoveCondition`, 0x004aeb60).
- **Such a switch also keeps the function a call.** It costs inlining budget although it
  leaves almost no code. When the original calls a small function that yours inlines
  everywhere, match that function first: its real source is probably bigger.
- **One call among inlined uses of the same function comes from the nested share.** If the
  original inlines a lookup everywhere except at one site, and even inlines it again after
  that, the lookup is called from a helper there and is bigger than its share. Accessors in
  the lookup (`p->GetNext()`, `p->GetType()`) make it big enough. Which cases use the
  helper and which spell it out decides the site: `RemoveAllConditionData` (0x004aea20)
  spells out its last case and calls the lookup in the one before; with a helper in the last
  case too, `MemberVarsToConditionInfo` (0x004aed30) calls it there.
- **The same member's address loaded twice** (`lea eax,[esi+24h]` for one call, `lea edi,[esi+24h]`
  for later ones, with a register free in between) means the first use does not come before the
  later ones on every path. `if (m_bMoving && Turn(&m_kTarget)) { ... } if (m_bMoving) { ... }`
  gives that. With the second `if` inside the first, VC6 keeps one address for all of them, and
  the jumps look the same either way (`AIPackageFollow::WalkToTarget`).
- **`mov bl,1; test bl,bl`** is an inline helper with a result variable of its own, assigned to
  the caller's flag. Set directly in the caller, the flag's test is jumped over
  (`AIPackageFollow::WalkToTarget`).
- **A member loaded before the call it is compared with** (`mov edi,[esi+1Ch]`, the call, then
  `fild qword`) is a local of its own, `unsigned int uiDistance = m_iDistance;`. Written straight
  into the comparison it is loaded after the call (`AIPackageWander::ChooseWanderTarget`).
## Lessons from `PlaySpellVFX` (0x00515d60)

- **A float stored and read straight back** (`fstp [f]; fld [f]; fcomp [zero]; fld [f]`) with
  no jump to the first `fld` is a value rounded to single precision before it is tested.
  Store it through an alias, `volatile float& fStored = fSize;`, and test the variable
  itself. (`SelectWeapon` and `GetHitDistance` have the opposite case: a `const volatile`
  alias that is only read.) A `volatile` variable gives the same test, but its later
  pushes become `fld; fstp [esp]` instead of `mov; push`. Try it only after ordinary forms:
  VC6 kept the value on the FPU stack with every helper, macro, cast and `double` tried.
- **That alias needs `if`/`else`**: `if (k == 0.0f) fStored = f; else fStored = f * k;` merges
  into one `fstp` after the `fmul`. Scaling `f` first, or a ternary, leaves out the reload.
- **`fld [a]; fmul st,st(1)` and a later `fstp st(0)`**, where ours has `fmul [a]`: copy one
  factor into the result and multiply that, `fResult = a; fResult *= b;`.
- **A clean-up that sits in one arm of an `if`** can be written once after all the arms. VC6
  moves it into the only arm that needs it, and the shared code that follows goes with it.
- **The same check in several arms as one inline helper** changes how the inlining budget is
  shared out: with `CheckScale` in all three, `NiPointer`'s constructor further down becomes a
  call, as in the original.
- **Reading a point's fields into itself** (`k = NiPoint3(k.x - m.x, ...)`) stores each result
  before the next load. With both operands in points of their own, the loads are grouped.
- **Scratch registers that are one step off from an argument on** (`mov ecx,[esi+14h]; push ecx`
  where the original uses eax, and every scratch register after it moved too): read the member
  into a local first and pass the local (`AIPackageWander::WalkToTarget`).
## Lessons from `VFXManager`'s destructor

- **`clear()` on a member list and the list's own destructor get different budgets.** The original
  calls the range `erase` in both, but `begin()` only in the destructor. `kList.erase(kList.begin(),
  kList.end())` inlines the range `erase` in the body; `kList.clear()` puts it one level deeper,
  where it stays a call.
- **What comes after an inline call decides whether its own calls are inlined.** The share of a
  helper's calls gets smaller with each later inline call, so one getter at the end of the
  function (`GetParent()`) turned `IsKindOf` in the loop back into a call.
- **`it++` costs more of the budget than `++it`** and compiles to the same code. If only the last
  small calls of a function are inlined where the original calls them, try that and the null
  test of the usual node cast (`if (pObject) return ...; return 0;`) before anything bigger.
- **To find out how much is missing**, add one inline function with a few lines of arithmetic whose
  result is not used, and vary its length. When some length matches, replace it with real
  code of that size; it must not stay in the source.
## Lessons from the breathing check (`MobileActor::CanBreathe`, 0x005299f0)

- **eax and ecx swapped for a reference and a height in a sum**: read the reference through the
  inline `GetReference()` and write the sum inside the condition, with no local for it. With
  the local, or with `m_pReference`, the registers stay swapped. Either order of the sum works.
## Lessons from the choice of an actor's group (`SelectActorAnimation`, 0x0053f2d0)

- **`xor ebx,ebx; mov bl,[n]; add bl,43h; push ebx`, with bl stored after the call**, is a sum passed
  to an `unsigned char` parameter and written out again for the assignment:
  `if (Has(iWeapon + 0x43)) m_ucGroup = iWeapon + 0x43;`. An `unsigned char` local for the sum
  goes through a stack slot of its own, and an `int` local is masked with `and`.
- **`mov [n],eax` for a value of which only the low byte is read** (`mov bl,[n]`) is an `int`
  local. An `unsigned char` one is stored as a byte, `mov [n+3],al`.
## When only the order of an address differs

`ActorAnimationController::ActionDataStateMachine` (0x0053fba0, 3,815 bytes) had its exact
size and two wrong bytes: `[eax+edx+0x38]` where the original has `[edx+eax+0x38]`, in two reads
of `m_acCurrentAnimGroup[m_ucAnimSectionCurrentAction]`. No rewrite of those two reads alone
changed them.

- The order depends on how many values the compiler tracks in the whole function. Real locals and
  parameters of inlined functions count, also in code far away from the read. Unused locals and
  constant arguments do not.
- The accessor `GetCurrentGroup(i)` adds such a parameter at each of its seven calls. Reading the
  array directly, together with a free `Unitize(Direction&)` instead of a member function, gave
  the original's order. With only one of the two it stayed wrong.
- The count has thresholds. As it fell, three float multiplications went wrong one after the
  other, then the two reads became right, and only then the multiplications again. List the offsets
  of the wrong bytes for each variant, not only their number: the variant with six wrong bytes was
  closer than the one with two.

Also there:

- `f(p->m_fTiming) >= p->GetActionTiming(...)`: the timing is loaded before the call when an
  inline accessor returns it, and after the call when it is a plain member.
- To copy a struct in part, write one plain statement for each member in the original's order. An
  inline `Follow(other)` helper gave other registers.
## Lessons from turning towards a point (`TurnToward`, 0x0053ed30)

- **`fabsf(f)` and `(float)fabs(f)` are not the same to VC6.** Both give `fld; fsub; fabs`, but in
  a sum of two they let the scheduler move other instructions differently: with `(float)fabs` the
  next statement's `mov al,[n]; test al,al` came between the load and the subtraction. Here only
  the last of the two had to be `fabsf`, and the axes had to be added x first.
## Lessons from the SplashController constructor

- **An instance of a template pointer type counts against inlining.** With the loaded textures as
  `NiPointer<Texture>`, the type `TextureMap` uses too, VC6 called `operator=` instead of inlining it
  in `SplashController::SplashController` (0x0054b390). As `NiPointer<SourceTexture>`, which they
  are, everything is inlined as in the original. A call to a folded `NiPointer` method that the
  original does not have can mean that a member has another pointer type.
- **Independent stores to globals are moved around, so one match does not prove their order.** Four
  units matched with the statics of `TextureMap::TextureMap` in a wrong order. This constructor
  keeps another value in a register there and matches with only two of the 24 orders. The other
  four match with the order that is used now, too.
- **`Texture* pTexture = m_aspX[n]; Set((T*)m_aspY[n], pTexture);`** loads the texture first. With
  both read in the argument list, the other pointer is first.
## Lessons from the head tracking (`AnimationData::HeadTracking`, 0x0046f910)

- **`fld st(1); fld st(0); fmul st(1)` at the start of a vector's length** is an inline length that
  returns `double`, `double GetLength() const { return sqrt(..); }`, put into a `float`. With one that
  returns `float` the copy is missing. The same inline gives all three lengths of this function.
- **`mov [n],eax; fld [n]; fadd` for the z of a copied point** where ours adds to the value it has
  just loaded: two points are copied first and changed after, `kA = p; kB = q; kA.z += f; kB.z += g;`.
  With each `+=` right behind its own copy the second point is loaded with `fld`.
- **`jne` over a short epilogue of its own in one branch** of an `if`/`else` that returns early came
  from `if (a || b) return;`. Two `if`s gave a `je` to the shared ending and a `jmp`.
- **A frame too big by one vector** when a local is only passed as an out parameter: put it and the
  call into an inline helper (`GetBoxTop`). Its slot is then shared with the other vectors.
- **An inline getter for a matrix column** takes the vector to fill as a parameter here. Returning it
  by value stored y with `fstp` and changed the registers up to the next calls.
## Lessons from the facing (`ActorAnimationController::GetFacingTo`, 0x0053efa0)

- **`fld [n]; fmul [f]` for one part of a vector and `fld [f]; fmul [m]` for another** when both are
  scaled by the same float: the vector is a copy of an earlier one, `kZero = ZERO; kAxis = kZero;
  kAxis.y = 1.0f;`. Copied straight from the constant, every part had the float first.
- **Two values popped after a dot product is stored, where ours pops one**: one part was a constant.
  Set it on the copy (`kAxis.y = 1.0f` after `kAxis = kZero`), not on the vector it is copied from.
- **A normalized vector in another slot than the difference it comes from** is a second variable,
  filled part by part in both branches. Normalizing the difference in place reuses its slot.
- **`x * x` before `y * y`, both read from memory**, came from `y * y + x * x + z * z`.
## Lessons from SpellEffectEvent

- **The form of each player test decides the registers of the whole function.** The same test can
  go through a helper on the `Reference*`, a helper on the `MobileObject*`, or be written out.
  Each inlined parameter counts as a local, and past a limit VC6 swaps saved registers everywhere
  and adds a stack slot. When only registers differ, change these forms one test at a time, also
  in tests far from the first difference.
- **`p->m_pTarget->GetAttachedMobileObject() == g_pWorldController->GetMobilePlayer()` written out
  asks for the player first.** Through an inline helper that takes the reference or the mobile
  object, the target is asked first.
- **`iMin + (int)(rand() * range * C)` in one expression turns into a `sub` with the constant
  negated.** With the float in its own variable (`float f = ...; return (int)f + iMin;`) it is
  `ftol` and `add`.
- **`goto done` to one `return bChanged;`** loads the variable at each exit; an early
  `return bChanged;` where it is still false becomes `xor al,al`.
- **Two more names in the enum of `game/game_setting_ids.h` change `SpellEffectOpen` and
  `BodyPart::CreateNode`.** Run the full build after adding a setting id there; the two this
  function needs are constants in its own file.
- **Two loads that swap after a header elsewhere gained a name** depend on how many names come
  before the function. Drop includes the file does not need before changing any code: without
  `game/actor.h`, which other headers bring in anyway, the function is exact again.
- **A deque iterator assigned from `begin()`** can give the right load order yet spill a flag
  much earlier in the function. In `UpdateCameraMode` all four iterators shared one stack slot.
  Moving the third-person hand lookup into the inline helper that calls the effect loop kept
  `bAttacking` in `bl` and restored both the frame size and the projectile call registers.
- **A point local shared by two branches** can depend on the source order even when
  VC6 emits the same branches. In `UpdateCameraPosition`, putting the orbit branch first
  lets its offset share the first-person body position's stack slot. Copying the offset
  into a local in the inline addition helper lets the two earlier camera references
  share a slot as well. With either change alone the frame was too large.
- **Clamp a float with two ternaries** to keep the two comparisons on the x87 stack.
  For the orbit calculations in `UpdateCameraPosition`, cast the whole product of
  the sine or cosine and the distance to float. Casting just the trig result spilled
  the distance and changed the order of the multiplies.
- **Grouping the squared components** changes x87 stack use in `CameraOrbit::ClipOffset`.
  For the clearance vector, `sqrt((x * x + z * z) + y * y)` consumes z early and keeps x
  live for the scaling step. The ungrouped sum was two bytes shorter.
- **A local for the picked node** before calling `GetNodeReference` selects the registers
  for the flag tests and distance store in both pick loops. The two scene-node lookups
  use `GetReference()` to put the virtual receiver directly in ECX.
- **An unsigned byte used as an array index** can need two separate conversions.
  `AnimationData::UpdateGroupSound` compares the initial group as a byte, then
  converts it to an unsigned index. Later iterations fetch the next group directly.
  That leaves the key index in EBX at the end of the loop and avoids an extra stack slot.
- **A getter for the data manager** can change the argument order of a series of
  calls. Using `GetNonDynamicData()` throughout the creature sound selection shares
  the load of the base object and the call to `GetCreatureSound`.
- **A member loaded between a null test and its branch** (`cmp esi,ebx; mov ecx,[edi+34h]; je`) is
  read into a local before the `if`: `MobileActor* pActor = m_pOwningActor; if (pCell &&
  pActor->GetCell() != pCell)` (`AIPackageWander::IsRunning`).
## Lessons from the movement physics (`MovementPhysics`, 0x0053e270)

- **The order in which VC6 adds squares or products follows its numbering of the function's
  locals and temporaries**, not the order in the source: all six orders of `x * x + y * y + z * z`
  gave the same code, and one local more or less, anywhere in the function, changed it. When
  only such an order is left, first remove locals that need no name.
- **Brackets round the factors of one term (`(z) * (z)`) can move just that term.** Round x or
  y they did nothing here, and `(z * z)` gave quite different code. The wind and the movement
  are normalised by two functions; only the wind's has the brackets.
- **`lea edi,[eax+2CCh]; mov eax,[edi]` for a member with a vtable** is an inline getter called
  twice, `GetEncumbrance(p).GetCurrent() > GetEncumbrance(p).GetBase()`. A local pointer gives
  `add edi,2CCh` after the vtable is loaded.
- **`test dl,1` with no jump after it** is an `if` whose two branches were the same.
- **The registers of a reference and a height swapped in a sum**: read the reference through
  `GetReference()` and write both water-level tests in one condition.
## Lessons from the choice of the movement animation (`SelectMovementAnimationAndUpdate`, 0x00540a90)

- **`fld [a]; fstp [b]` for a float that is only copied** is an inline setter with a `float`
  parameter, `SetMovementSpeed(p, m_fSpeedMultiplier)`. The plain assignment copies through an
  integer register. Setting a constant, or a local, gives the same code both ways.
- **A byte stored in a stack slot before a call, then read back whole with `and reg,0FFh`** is an
  `unsigned char` argument of an inline function, evaluated before the object it is used on:
  `GetTravelDistance(pReference->GetAttachedAnimationData(), m_ucAnimGroupMovement)`. Indexing the
  array directly reads the member after the call.
- **A pointer member loaded after the `push` in every branch of a switch** means that the inline
  function holding the switch takes the owner. Passing the pointer loads it before.
- **Two registers swapped where a call goes through an actor's reference**: use `GetReference()`.
## Lessons from the player's visuals (`MobilePlayer::UpdateVisuals`, 0x005679e0)

- **One pointer copied to several places, `mov ebp,eax; mov [n],eax; mov ebx,ebp`**, is an inline
  getter called again for each use: `GetReference()->m_kPosition.x, GetReference()->m_kPosition.y`.
  Reading the member each time, or a local, copies it less often.
- **A point copied without its unused z** is declared first and assigned after,
  `NiPoint3 k; k = *p;`. Initialising it, `NiPoint3 k = *p;`, copies all three.
- **`fstp [n]` for the z of a difference whose length is taken, x and y staying on the stack**, is
  an inline `operator-` that returns `Offset(a.x - b.x, a.y - b.y, a.z - b.z)`. A constructor that
  takes the two points kept z on the stack too.
- **`sar eax,0Dh; shl eax,0Dh`** is an inline `(int)f >> 13` multiplied by 8192. Shifted back
  with `<< 13` it becomes one `and`.
## Lessons from the blood splash

`SplashController::SpawnBloodSplash` (0x0054b8b0) is mostly vector arithmetic in small helpers.

- **`fst [f]; fmulp` or `fstp [f]; fmul [f]`** for the first of three products with one factor: the
  order of the helper's parameters decides it. `Scale(GetWidth(p), kPoint)` gives the first form
  and `Scale(kPoint, GetWidth(p))` the second. The order of the factors inside the helper changes
  nothing.
- **Two constant factors in a row that are not combined.** With
  `return (float)(p->m_usHeightRescaled * 0.03125f);` a later `* 0.2f` stays a multiplication of its
  own. Without the cast VC6 multiplies by one combined constant.
- **A length computed from copies on the x87 stack** (`fld st(2); fmul st(3)`) had
  `double fZ = kPoint.z; double fY = kPoint.y;` in the helper that normalises. With `fY` declared
  first, y was not reloaded from memory as in the original.
- **An argument that is pushed after a call for another argument**: that call's result was a local.
  VC6 would otherwise push the last argument before the call.
## A function with a __try block

`mov eax,1; ret` in the middle of a function, followed by `mov esp,[ebp-18h]`, is
the filter and the handler of a `__try`/`__except`. They belong to the function
around them. The frame of such a function keeps a slot for every local, used or not,
and one for what each inlined getter returns, so its size tells how many getters the
source called: too small, and a field read should go through one (`SaveRecordSpecific`
of `NPCInstance` and `CreatureInstance`).
## A square with one factor read as `double` (`ActorAnimationController::Jump`, 0x00541ca0)

`Jump` unitizes a vector that was just set from two floats. The original keeps Y in the vector while it computes
`sqrt(x * x + y * y)`, and squares X before Y. The obvious sources give one or the other:

- **Set from a temporary** (`kMove = NiPoint3(x, y, 0.0f)`): the squares are in the right order, but Y stays in the
  temporary, 12 bytes further on the stack.
- **Set directly by a constructor:** Y is in the right place, but the squares are ordered differently.

Setting it directly and reading one factor of Y as `double` gives both:

```cpp
FlatDirection kMove(kWalk.x, kWalk.y);
...
float fLength = (float)sqrt(x * x + (double)y * y);
```

The cast adds no instruction, because `sqrt` takes a `double` and the x87 computes in one precision anyway. It only
makes the two factors of the square different expressions to the compiler. A helper that takes a `float` X and a
`double` Y gives the same code. Casting X, or both, does not. Try this when a sum of squares has the right
instructions in the wrong order.

## Lessons from round 244 (UI elements)

- **`test eax,eax; setne cl; test cl,cl` in a condition** is a comparison with a temporary smart
  pointer (`a[i] != ChildPointer(0)`): its destructor runs between the comparison and the branch
  (NiTArray's Compact, 0x0058c3d0).
- **`x >= 0 ? x : LIMIT` and `x < 0 ? LIMIT : x`** are not the same: the order decides whether VC6
  copies what follows into both branches (`Element::SetWidth`, 0x00581130).
- **A test that has just been made is made again.** `do { if (!pNode) pNode = p->x; if (pNode)
  return pNode; p = p->m_pParent; } while (p);` keeps the second one, a plain `while` does not
  (GetNodeOrAbove in ui_element_nodes.h).
- **`mov edx,[ecx+88h]` once, then `mov ecx,eax; test ecx,ecx`**: the null test belongs to the
  helper (`if (!pElement) return 0;`) and the caller passes `m_pParent`. With the test on
  `pElement->m_pParent` in the helper, VC6 tests the first load (`UpdateScreenPosition`, 0x00587050).
- **`mov BYTE PTR [n],10h` for an argument the called copy takes as an int**: the expanded copy is
  a helper of its own with an `unsigned char` parameter (`AllocateChild`, 0x0057b390).
- **`mov cx,ax; dec ax; mov [g],ax; mov [n],cx`** is `UI_ID id = g--;` followed by a use of `id`.
  Storing `g--` straight into the union writes the value before the decrement.
- **A member expanded in one file and called in another** can have its `inline` definition in the
  file that expands it (`UpdateNodes`, 0x00586a00). The registered copy stays where it is.
- **`push size; call operator new`** gives the true size of a class. `Element` is 0x184 bytes; the
  missing 16 were a second string.
- **`std::string` copies that call `assign` or `_Eos`** where yours expand them need another
  inline call later in the function. An empty one shows how many; look for the real one, and leave
  the function unmatched if nothing points to it (`SetMenuID`, 0x00589680).

## How VC6 decides which variable gets a register first (`UI_OpenDialogueMenu`, 0x005be3d0)

When every instruction is right and only `esi`, `edi`, `ebx` or `ebp` are exchanged, two variables were given their
registers in the wrong order. The order can be worked out by hand. It comes from tracing the compiler (`C2.DLL`).

VC6 scores each variable, and the highest score takes a register first. The score is a sum over the blocks of the
function, where a block is a piece of code without jumps or labels inside it (a call does not end a block):

- **Active variables of a block:** the variables used in it, plus the constants used in it. A constant such as 0 or 1
  counts as one variable if the function uses it more than once. The number is doubled for each loop around the block.
- **A block that uses the variable** adds 2 x its uses x the active variables.
- **A block the variable only passes through** subtracts the active variables once.

So a use in a long block with many variables weighs far more than one in a short block. In `UI_OpenDialogueMenu`
the menu had 135 and the frame 132, and the original has the frame first. What to change follows from the sum:

- **Fewer uses in the heaviest block.** Here the menu had six uses in a block with seven active variables, 84 of its
  135. The original calls `TimingUpdate` in both branches of `if (!pMenu)`:

  ```cpp
  if (!pMenu) {
      pMenu = UI_CreateMenu(g_idMenuDialog);
      UI_SetupDialogMenu(pMenu);
      pMenu->TimingUpdate();
  } else {
      pMenu->TimingUpdate();
  }
  ```

  VC6 merges the two equal branch ends into one call, but only after it has chosen the registers. The machine code is
  the same as with one call after the `if`. The use has moved out of the long block, and the menu drops below the
  frame.
- **One named value fewer in the block.** A value passed through an inline helper's parameter is a variable of its
  own; an argument written directly in the call is not.
- **Changes that leave the score alone.** Types of parameters, inline getters, `do { } while (0)`, conditions that are
  always true, repeated null tests and unused variables made no difference to either score.

## Lessons from round 245 (UI elements)

- **A value that goes through a helper as a `PropertyValue`** counts differently from an `int`: each
  read of it (`GetInteger(kValue)`) is an inline call, and calls later in a function decide how much
  of the earlier ones is expanded. `CreateWidget` (0x00588140) calls `map::insert` only with
  `SetPropertyValue(pOwner, id, ElementValue(pElement), 8)`.
- **`return "";` after an `if`/`else` that both return** is never reached and leaves no code, but it
  is one more inline call, so the string copies before it call `assign` (`GetTextString`, 0x00580c50).
- **`map::find` called rather than expanded** has the same cause: another inline call follows. In
  `FindPartRootOrComponent` (0x00582b80) it is the helper that tests the id in the second loop.
- **The first function in a file that takes a string apart** gets its own copy of the epilogue
  (`dec al` and a full exit) where later ones jump to the shared one. Put another function with an
  exception frame before it (`SetTextString`, 0x00580d20).
- **A callee that ends in `mov eax,[arg]; mov [eax],ecx; mov [eax+4],edx`** returns an 8 byte
  structure. A caller that ignores it still reserves the space (`UpdateSizes`, 0x00583e60, in
  `PerformLayout`).
- **`push ebp` for an id with no `movsx`** means that the callback's parameter is a short.
- **`bool b = false; ... return b;`** and an early `return false` give different registers in the
  whole function (`DispatchInputEvent`, 0x00583460).
- **`mov eax,ds:20h`** is a member read through a pointer known to be null: an original mistake that
  the source has to repeat (`MoveToParent`, 0x00583300).

## Lessons from the link under the mouse (`Element::FindLinkAt`, 0x00587e20)

- **An indexed array and a stepped pointer give the same loop but different registers around it.** For
  `pVertices[j].x` VC6 makes its own pointer (`add esi,0Ch`), so the loop looks like `pVertex++`. The array
  variable then ends where the loop starts and is given a register on its own. A pointer stepped by hand is one
  variable from its load to the end of the loop, and here that exchanged `esi` and `edi` in the enclosing loops
  while the inner loop was already right. When only the outer registers are exchanged, change how the inner loop
  walks its array.
- **`int iShapeX = i + (int)floor(f + 0.5f)` with `f` taken by `const float&`** loads the float after the integer's
  owner. By value it is copied first.
- **Two reloads after a loop in the wrong order** followed the order of declaration. `Element** pp = 0;` at the top
  of the function, with the real value assigned later, puts the reload of `pp` after that of `pLink`. The zero is
  removed, but without it the order is wrong.

## Lessons from round 246 (menu input)

- **`vector::erase` called where yours is expanded** needs 13 to 16 more inline calls after it. In
  `MenuInputController::Update` (0x0058e190) plain getters (`GetID(p)`, `InMenuMode()`) used for every
  read supply them; reading the members directly does not. Count what is missing with empty inline
  calls first, then look for reads that can be getters.
- **`and eax,0FFFDh` on an `int`** (not `0FFFFFFFDh`) is a mask of 16 bits: `i &= (unsigned short)~2`
  (`TranslateKey`, 0x0058f570).
- **`mov ecx,[obj]` before a call to a function that never reads ECX**: it is a member function that
  does not use `this` (`InputController::TranslateScanCode`, 0x004069b0).
- **A search loop with the parent spilled to the stack** next to calls of the recursive version is a
  second function with the same loop: VC6 never expands a function that calls itself
  (`FindElementUnderCursor` in menu_input_inlines.h).
- **A class whose first fields are a pick's settings** is one: `MenuInputController` derives from
  `NiPick`, and its constructor calls `NiPick`'s.

## Lessons from the clipping rectangle (`Element::UpdateClipRect`, 0x00586c80)

- **A member read before a call that comes later in the same expression** was read through an inline getter.
  In `m_iMaxY - m_iMinY >= GetHeight()` VC6 does the call first and reads the members after it; in
  `GetMaxY(this) - GetMinY(this) >= GetHeight()` both values are taken before the call and subtracted after it
  (`mov edi,[esi+134h] / mov ebp,[esi+130h] / call / sub edi,ebp`). They need registers that survive the call, so
  the difference shows in the registers of the whole function.
- **The size can be right and hide this.** Compare the order of loads and calls at the end of the function before
  trying other declarations or other clamps at the top.

## Lessons from AnimationData::Update (0x0046c860)

- **Inside `if (i == 0)` VC6 folds `a[i]` to `a[0]` late**: the address is the same, but stores keep
  their source order and a value is loaded again after them. If a block for one index has stores in
  order and reloads where yours caches, write the loop variable there, not the constant. It can
  differ from line to line.
- **`fstp` then `fld` of a sum that is tested next**: the sum is made by a small helper
  (`AddTo(&kSum, kPoint)`); written out, VC6 keeps the value on the FPU stack (`fst`).
- **`sub eax,2 / je` for a single value** is a `switch` with one case
  and a `default`, not an `if`, which compares with 2.
- **A loop over an array whose counter disappears** (`lea ebx,[this+38h]`, then compares
  `ebx + (-38h - this)`): the element is read again at each use. A local copy keeps the counter.
- **A small checked getter expanded 42 times** leaves little room for helpers around it. Here
  four small ones fit; more of them, or one that holds two of the getter's calls, stop VC6 from
  expanding something later in the function. Test helpers one at a time, then together.

## Lessons from round 247 (maintenance)

- **A frame that is too big, with an argument loaded again**: check the last member of a structure
  passed by value. The notice timers (0x005f55f0, 0x005f56d0) had it set to a made-up value; with the
  real `FrameCall`, whose last member the callers leave unset, they match.

## Lessons from the waiting menu events (`MenuInputController::ProcessEvents`, 0x0058f060)

- **`else if (a && !b && c)` and `else if (a && !b) { if (c) ... }` are not the same** when a later `else if`
  tests `a` again. With the `&&`, `a` stays alive while `c` is tested, so `c` can't be loaded into its register.
  The original loading `c` into the register that held `a` (`mov al,[c]` after `test al,al`) means the nested form.
  Here that one test changed 133 of 445 instructions, up to a register for the constant 0 at the top.
- **`xor bl,bl / test eax,eax / je / mov bl,[eax+76h]`**: the flag is false first and then set,
  `bool b = false; if (p) b = p->m_b; return b;`. `p ? p->m_b : false` clears it in a branch of its own.
- **To find which test keeps a constant 0 in a register**, change the zeros of the source one at a time
  (`== 0` to `== 1`, `= false` to `= true`) and count the differences again. The build no longer does the right
  thing, but the one place that puts everything else right is where the source is wrong.

## Lessons from round 248 (AnimationData and the mirrored body parts)

- **`fld [field]; fmul st,st(1)` ... `fstp st(0)` where yours multiplies by the member in memory**: the
  field was read through an inline getter, which keeps it on the FPU stack and swaps the operands
  (`AnimationData::UpdatePose`, 0x0046e970).
- **The switch variable instead of the constant, inside its own case** (`Copy(iBodyPart)` in
  `case ANIM_PART_LOWER_BODY:`), keeps a float that was just stored on the FPU stack
  (`AnimationData::StartCurrentGroup`, 0x00470df0).
- **Comparing a `signed char` with -1 or its unsigned copy with 0xFF** decides whether the value stays
  in a register.
- **A copy loop that takes its addresses from the source** (`lea eax,[src+0Ch]`, `sub dst,src`) walks two
  pointers: `i++, pFrom++, pNew++`. With `pNew[i]` and `pFrom[i]` VC6 takes them from the target
  (`AnimationData::MakeInPlace`, 0x0046bd50).
- **`rep stos` of a table after `[p] = vtable` with no change of the exception state** is a class with its
  own constructor. A base class with a destructor adds a state for the time after it.
- **The same steps with a different call pattern in two functions** (`MirroredNode`'s constructor and
  `CreateClone`) come from helpers nested one level deeper in one of them. Try each place both ways,
  written out and as a helper, before changing the helper itself.
- **A getter for a pointer that is read again and again** (`GetParent()`) gives the operators in the same
  expression a smaller share of the budget: they become calls (`MirroredNode::UpdateWorldData`, 0x004762e0).

## Lessons from `InfixToPostfix::Parse` (0x00478620)

- **VC6 joins two equal block endings only when they are more than 20 bytes long** (two blocks that both
  jump to the same place, `/O2`). It adds up the sizes from the first equal instruction on and stops
  at 20 or more; the endings are joined when that sum is above 20, so a sum of exactly 20 is refused. Of two
  blocks where one falls through into the common code, any equal ending is joined.
- **In the first function of a file those sizes are too small.** A variable on the stack counts 3 bytes there
  (as if addressed through `ebp`), and 4 in every later function (`esp`). So when the text of two blocks is right
  but the original shares their ending and ours has it twice, put the function in front of it that the
  original has there. Here that is the class's constructor, 24 bytes before `Parse`; even an empty function
  does it. This is also the reason to keep small constructors in the file of their class.
- **Two loads in the wrong order** (`mov edx,[a] / mov esi,[b]`, nothing else different) can depend on the number of
  declarations before the function. Here it flips every 32 or so, whatever they declare. Try 0 to 64 extra
  `extern int`s first; if one band matches, include a header that lands in the middle of it, not at its edge.
- **An object cleared through a small inline function** (`ClearStack(m_kOperators);`) is stored in another order than
  the plain member (`m_kOperators.m_iTop = -1;`), here around the pushes at the top of the function.
- **A second error block that does nothing new can still be there.** VC6 joins equal blocks, but it hands out
  `eax`, `ecx` and `edx` before that. When the last block has the wrong one of the three, look for an
  `else` whose error block is the same as an earlier one (`if (pcInfix) { ... } else { out of memory }`).

## Lessons from round 249 (error messages and formulas)

- **The register of each error block shows where its test stands.** VC6 hands `eax`, `ecx` and `edx` out
  in turn to the blocks `m_iError = n; Trace(text[n])`, in the order it generates them. When that order
  runs backwards inside one case, the tests are nested, `if (!IsEmpty()) { ... } else { error }`, and not
  early returns. Blocks with the same number and register are then merged, and the last one stays
  (`InfixToPostfix::Evaluate`, 0x004790e0).
- **`if (!n) return 0; if (m_iError) return 0;` and `if (!n || m_iError) return 0;`** give the same code
  there, but the extra exit changes which merged error block stays, 2,700 bytes further on.
- **A flag set in every branch** (`kResult.m_bFloat = true` in three of four), not once before them,
  decides whether VC6 merges the ends of two cases and which registers a value from an inline `Pop()` gets.
- **`cmp byte ptr [token],0 / je`, then `lea eax,[token] / test eax,eax / je`** at the start of a loop:
  the pointer is set to 0 when the text ends (`if (!*p) p = 0;`) and the loop tests the pointer.
- **A value copy of a parameter** (`char* pcTo = pcToken;`) frees the parameter's stack slot, and a local
  variable moves in (`InfixToPostfix::ReadToken`, 0x00478e90).
- **Reading a field through a getter of its owner** (`g_pGame->GetLoadScreenManager()->IsSplashShown()`)
  gives another register than the plain members. A flag getter that shifts an `unsigned int` gives `shr`,
  one that shifts an `int` gives `sar` (`ReportError`, 0x00476e20).
- **One smart pointer whose destructor is called and others written out in the same function**: the called
  one sits in a small helper that returns the plain pointer.

## Lessons from CreateAnimationGroups (0x004c30f0)

- **Every instruction right, but spilled variables have each other's stack slots**: the slots go by how often a
  variable is used, and VC6 counts before it merges the equal ends of branches. Look for a block that was
  written twice. The volume in a note is cut off in both arms of `if (pcSeparator) {...} else {...}`, one for
  the comma and one for the space, as the pitch is after it. `if (!p) p = strchr(...)` gives the same code
  with one use less.
- **A null test of a pointer that cannot be null** (`lea esi,[eax+1]`; `test esi,esi`) hints at the same: the
  test stands after the `if` and also covers the path where nothing was found.

## Lessons from round 250 (path search and MobileActor)

- **`cmp al,bl` (a register that holds 0) after each of several virtual calls**: an inline helper with a
  named `bool` for every call and an early return after each one. The same tests written with `&&` give
  `test al,al`. Such a helper also moves the `else` block to the end of the function
  (`MobileActor::SetupCollision`, 0x0052b9d0).
- **Two registers swapped in the whole function, or in one line far from the cause**, can come from any
  place that uses the constant 0. In the same function `IsNode(p) ? p : 0` written in the argument, without
  the null check of `AsNode()` in front of it, gave `this` and the last loads their registers.
- **`GetCurrent() * 0.1f` or `f = GetCurrent(); f *= 0.1f;`**: with the second, the next load comes before
  the `fmul` (`UI_Merchant::AcceptsBarterOffer`, 0x0052ad30).
- **`fcomp st(1)` with `fstp st(0)` in both exits**: the value is scaled inside each arm of the `if` before.
  VC6 merges the equal ends of the arms, and the comparison starts a new block (same function).
- **The order of the terms in an inlined distance** depends on how the helper takes its points. A member
  function with six `int` coordinates matched where one with two references did not
  (`AIPath::FindClosestNode`, 0x00545c40).
- **The same pointer field loaded once per component** (`GetReference()->m_kPosition.x`, then `.y`) is a
  getter used for each component; the plain member is loaded once (`MobileActor::PhysicsC`, 0x00523da0).

## Lessons from the parked Landscape functions

- **Outer loop counters in the wrong stack slot**: write a product of the outer counter inside the inner loop
  (`pPoint->m_fV = iRow * TEXTURE_PER_FIELD;`), not in a local before it. VC6 moves it out of the loop by
  itself, but its own temporary is numbered after the counters (`CreateLandGeometry`, 0x004ca3c0).
- **The first `fmul` of a converted vector one instruction early**: convert the three components into `float`
  locals first and multiply them after (`Landscape::SaveRecordSpecific`, 0x004cb5e0).
- **`esi` and `edi` swapped in a nested loop with a moving output pointer**: the original keeps a row pointer
  that is copied from the inner one after each row. The copy leaves no instruction, but it counts as a use in
  the outer loop and changes which pointer gets `esi` (same function).
- **A cast whose null test uses `test reg,reg` although a zero register is there**: write it as nested `?:`
  (`p ? (p->IsKindOf(...) ? p : 0) : 0`). VC6 then knows that the pointer is set and drops the test after a
  test of the same pointer (`Landscape::ShowBorders`, 0x004ce0e0).
- **Two points that share a stack slot** are declared in different scopes. Order of declaration in one scope
  does not matter. The second side of the triangle in `Landscape::GetNormalAtPosition` (0x004ccc30) and
  everything that uses it needed a block of their own.
- **Which operand of an `fadd` or an `fmul` is loaded first, when both are locals in memory**, does not follow
  the order in the source. It follows how VC6 numbers the variables, so change the route to them: a sum in a
  `float` local of its own (`float fX = kPosition.x + kCorner.x; kPosition.x = fX;`) against `+=`, or a
  reference to the point passed to the same inline helper. It can be chosen for each component
  (`Landscape::SetNeighbours`, 0x004cbf10, and `GetNormalAtPosition`).
- **Read the `literal-bad` lines first.** A wrong constant leaves every instruction the same, so it is easy to
  miss among differing registers. In `SetNeighbours` the distance to the neighbouring cell is 2.0, not 256.0.

## Lessons from round 251 (maintenance)

- **`return false` as `mov al,bl`, with `xor ebx,ebx` before the first call, while every success exit is
  `mov al,1`**: one `bool bHandled = false` at the top that every branch sets and the end returns. VC6 copies
  the end into the branches where it knows the value. For that a branch in the middle must set the flag and
  go on, with the next test guarded by it (`if (!bHandled && ...)`), and not return
  (`MenuInputController::KeyboardInput`, 0x0058e8a0).
- **A `push` of an argument one instruction early**: a value read before the call sits in a local of its own
  (`float fDelta = ...; m_fTimer += fDelta;`, same function).

## Lessons from DataLoader::LoadSaveGameRecords (0x004c54c0)

- **`this` and the constant 0 in each other's registers through a whole function, with one `push` shared too
  late between merged calls**: look in the inline helpers, not in the function. In `MoveLoadingBar` only
  `SetSplashImage` had to be called on `g_pGame->GetLoadScreenManager()`; `PickSplash`, the line before it,
  needs the plain member. An object from a getter is evaluated before the arguments are pushed, so the
  `push` ends up in the shared part, and that also changes which of the two gets `ebp`.
- **Two neighbouring instructions change places after a tidy-up that removes a declaration**: try it without
  the headers that the file does not use, before keeping a declaration that nothing needs.

## Lessons from UI_MapDragStep (0x005eefe0)

- **Which variable gets the last register can hang on one point.** VC6 weighs each use of a variable by the
  number of variables in the same block. Naming a pointer that is used once (`Element* pLocal = FindChild(...)`)
  adds one in that block, which was enough for the menu pointer to keep `ebp` over the nearest marker.
- **The order of two loads before a call follows the locals they are read into.** Reading Y and then X into
  locals in each arm gives `mov eax, [Y]` before `mov ecx, [X]`, also after VC6 merges the arms.
- `mov cl, [eax+N]; test cl, cl` right after a call that returned `eax` is a direct test of the member. A
  `bool` local gives `al`.

## Lessons from rounds 252 to 256

- **A call written in both branches of an `if` is merged**, which changes registers. An early `break` in
  place of `else if` changes which tails are merged.
- **`setne cl; test cl, cl` when an array item is compared**: the other side is a temporary null pointer
  object (`a[i] != Pointer(0)`).
- **A member that a busy header only declares, expanded in one file**: define it `inline` in an in-header
  form in that file instead of editing the header.
- **A `jmp` out of one branch into the tail of the other** means the original runs those statements in both.
  Write them in both, even when it looks like a slip in the game (`UI_QuickMenuShowItem`, 0x00607830: the
  magic barter icon also gets the selected icon's height).
- **A constant argument `push` comes before an inner call here and after it in the original**: split
  `CreateLabel(...)->SetPaletteColour(x)` into a local and a second statement.
- **A new header or template instantiation renumbers a file's `_$E` initialiser names.** When that line in
  `build/units.json` is another contributor's, declare a small local view instead of including the header,
  so their entry stays as it is (`menu_open_variants.cpp`).
- **`_$E`: `jmp F`** is what a `static B b;` with an inline constructor that only calls `F` compiles to.

## Lessons from round 259

- A "side or all sides" getter matches as `if (side <= 0) return all; return side;`.
  The ternary and the `side > 0` form are a few bytes shorter.
- `fild` followed by `fdivp` where ours has `fidiv`: the original converted the
  integer into a float local first (`float fDivisor = (float)i;`).
- An early `return 0` kept as its own block can come from testing the values
  through a small inline bool helper.

## Lessons from the archive search (`TES3Archive::FindFile`, 0x00493b20)

- **A three-way comparison result that is tested again after the inlined code** (-1,   or 1 in a
  register, then `test`) can be a field of a small struct. Written to a plain `int`, VC6 jumps straight
  from the inlined comparison to the right branch. Written to `kProbe.iOrder`, next to the index it
  belongs to, the value survives and is tested again.
- **A cached result has its own copy of the struct.** `const Probe kLast = {index, Compare(...)}`, copied
  to the shared result only when it is a hit, keeps the cached index and the loop's index in different
  registers. One variable for both gives them the same one.
## Lessons from the cell loader (`DataHandler::UpdateCellThreadLoader`, 0x00486620)

- **A loop whose pointer and counter are set up in the other order** can have a constant that was a
  variable. `1 << ((2 - i) * 3 + 2)` and `int iColumn = 2; ... 1 << ((2 - i) * 3 + iColumn)` give the same
  instructions, but the counter is set before the array pointer in the first and after it in the second.
  Every other spelling of the constant (`8 - i * 3`, an inline helper, a two-dimensional array) gives the
  first order.
- **`fld` of a constant between the two halves of an `abs`** means that the first difference was already
  stored before the second value was worked out: write the two axes one after the other.
## Lessons from Script::FetchInstruction (0x00500510)

An 8,814-byte `switch` whose cases mostly repeat the same few reads. The
compiler folds the repeated endings together, so the emitted code shows
neither how many copies the source has nor the order they were written in.

- **Write every case out in full.** Natural repeated copies matched; `goto`s,
  fall-throughs and invented branches that imitate the folded layout did not.
- **The order of the source cases can differ from the emitted order.** A case
  whose body folds away completely leaves no trace: even its jump-table entry
  becomes that of the surviving copy. The trace is in the registers. Temporaries
  rotate `eax`, `ecx`, `edx` in source order, and an inlined text `memcpy`
  restarts the rotation. A case that is one step off has a vanished body ahead
  of it. Here `Face` belongs after `CenterOnExterior` and `AITravel` after
  `AIFollowCell`.
- **Endings fold only above a minimum size.** Identical endings are joined when
  their instructions, plus the weight of the exit jump, come to more than 20;
  exactly 20 stays separate. Identical whole blocks always join. An earlier
  fold adds weight to the exit jump, so the order of folding matters.
- **`break` and `return` differ even when both only leave the function.** They
  put the exit at a different place in the folding order. One group using
  `break` among cases using `return` kept its own copy.
- **Terminator before or after the advance.** `text[length] = 0` ahead of
  `counter += length` in some cases and behind it in others is a real
  difference in the source, and it stops the two families from folding.
- **Read a global directly before testing it.** Copying
  `g_pScriptLocalVariables` into a local let the compiler store the tested
  zero register; reading the global gave the original `mov [x], 0`.
- **A float returned through a local** is copied as an integer. Returned
  directly from the member it goes through the floating-point stack.
## Lessons from `ScriptCompiler::GetVariableType` (0x004fc090)

- **Shared code in the assembly is often repeated code in the source.** The
  branches for a script, a cell, a faction, a race and a dialogue all jump to
  one `inc [count]` followed by one copy of the name. Written that way, with
  `goto` or with the name after the `if` chain, 7 to 150 lines differ. Written
  out in full in every branch (`ENCODE_BYTE('c') ENCODE_STRING(name)`), VC6
  merges the copies itself and the function matches.
- **Where the merged code is entered shows what each branch contained.** The
  branch for objects has its own `inc [count]` and enters one instruction later
  than the others. Its letter is written inside a `switch` and its name after
  that `switch`, so the end of the `switch` keeps its increments separate.
- Repeating the code also decides the scratch registers of the instructions
  before the merge (`mov ecx, [count]` instead of `mov edx, [count]`).
## Lessons from `Element::GetMemberProperty` (0x005816c0)

- **A flag that is stored, reloaded and returned at the end of every case is
  set once, after the `switch`.** `mov [flag],1; mov al,[flag]; ...; ret` in
  each of 45 cases looks like `flag = true; return flag;` repeated, or like a
  `volatile` read. It is `break;` in the cases and `bFound = true;` after the
  `switch`. VC6 copies that ending and the `return` into every case after it
  has assigned the registers, too late to replace the reload with the constant.
- **The same thing decides the registers.** Set in every case, the flag has 48
  uses and takes `ebx`. Set after the `switch`, it has a few and stays on the
  stack, and `ebx` goes to the parameter that the original keeps there.
- **Which of two equal endings is kept depends on where they go next.** With one
  `bFound = true` after three `switch`es the first copy was kept and the later
  case jumped back to it. With one after each `switch` it is the other way
  round, as in the original. Compare jump targets too: everything else can be
  equal while they differ.
- A float member that is copied with `fld`/`fstp` instead of through an integer
  register was passed to an inline function as a `float`.

## Lessons from the stats pane's tooltips (`UI_StatPaneHelpEvent`, 0x00627d70)

- **A counter that is reloaded at the top of the loop** has a path into the loop top where it is not
  in a register. `if (x == -1) break;` and `if (x != -1) { ... }` have the same instructions, and only
  the target of the `je` differs: with `break` it leaves the loop, without it it goes to the `inc`.
  The second form keeps the counter in `eax` across the back edge, and the start value is made with
  `xor eax, eax` instead of being stored as a constant. Follow the jump before choosing the form.
- **The step to the records as an inline getter** (`GetRecords()->GetSkill(iSkill)`, with `GetRecords`
  returning `g_pDataHandler->m_pNonDynamicData`) lowers the index's priority for a register compared
  with the written-out call. A helper that also makes the `GetSkill` call does the same, but is
  evaluated before the other arguments: `push 0; push 0; push ebp; call GetSkill` rules it out.
- **A key read into a local of an inline getter** (`PropertyKey kKey = ...; return
  pElement->GetProperty(kKey, ...)`) moves the scratch registers on by one compared with passing the
  key directly.
## Lessons from the MP3 decoder's synthesis filter (0x0045a910-0x0045c8bd)

- **The order of the terms in a long floating-point sum is VC6's, not the source's.** It sorts the
  terms by its internal numbers, and every earlier temporary in the function shifts those. Rewriting
  the sum changes nothing. What comes before it does: a loop variable declared in each `for` instead of
  once for all of them, or `position++; position %= 1152;` instead of `position = (position + 1) %
  1152;`. When one copy of a repeated block matches and the others do not, look for a wrong number of
  temporaries in the block.
- **The same holds for which operand of an addition is loaded first.** Here all sixteen sums load the
  later sample first once the array is read through a local pointer (`const real* s = samples;`).
- **A value left on the x87 stack for a long time** is easy to read as the wrong variable. `fxch; fchs;
  fstp [a]; fstp [b]` stores two different values, `-p[0]` and `p[1]`. Count what is on the stack before
  taking it for one value used twice.

## Lessons from Game::Initialize (0x00417880)

- **A scene member that must be loaded before the object its child is attached to** is a smart pointer in the
  original. `root->AttachChild(m_spChild, true)` runs the conversion first; a raw member is loaded last. Many
  odd-looking locals in a draft disappear with this.
- **A value read before the pointer it is stored through** comes from an inline getter or setter
  (`SetVolumeVoice(pAudio, m_ucVolumeVoice)`), not from a local.
- **One right change near the end moves registers and the stack frame from the middle on**: look for the cause
  in the other long-lived variables, not near the change. A variable's priority for a register grows with its
  uses in a block times the number of variables and repeated constants in that block. Here a local for the
  render target before `InitPicking()` raised the inventory camera above the font material, and all
  registers fell into place.
## Lessons from MenuController::Initialize (0x00593b90)

- **`mov ecx, offset "text"; test ecx, ecx; jne`** on a literal is an inlined function that calls
  itself for a null argument. `UI_RegisterID` is `if (!pcName) return UI_RegisterID(" ");` followed by
  the lookup: VC6 expands it once and leaves the inner call, and turns the recursion into a loop in the
  function's own body.
- **The object is loaded before such a name is registered** when the whole call is in an inline
  helper (`CreateNif(pParent, pcName, pcPath)`). Written out, the object is loaded last.
- **Two small inline functions, one inside the argument of the other,** (`SetElementID(pElement,
  GetUnnamedID())`) give the copy of a 16-bit value another scratch register than one helper or none.
- **A smart pointer assigned from another smart pointer** compares and stores through the source's
  address and reads it again after the release (`cmp ecx, [esi+8]` ... `mov eax, [esi+8]`). Assigned from a
  plain pointer, the new value is in a register all the way. `NiPointer` has no such assignment in
  `ni/NiRefObject.h` yet, so VC6 copies the pointer without counting: the missing code is the clue.
- **Repeated code that is written out 49 times** in the original was not an inline function: that would
  have run out of its inlining budget and become a call.

## Lessons from the shadow volume's mesh (`ShadowVolume::FillMesh`, 0x00436f80)

- A stack slot that is written once per group and read many times can be a
  repeated expression rather than a variable. The slot at `[esp+14h]` holds
  `usFirst + 1`. The source writes that expression at every use:

  ```cpp
  usFirst = usVertices;
  pVertices[usVertices++] = kA;
  pVertices[usVertices++] = kB;
  pusIndices[usIndices++] = usFirst + 2;
  pusIndices[usIndices++] = usFirst + 1;
  ```

  `usFirst` is a copy of `usVertices`, so VC6 sees `usFirst + 1` and the
  first `usVertices++` as the same value. It keeps one temporary for all of
  them, in every loop of the function.
- With a `usSecond` variable the uses are split between the variable and
  VC6's temporary. The code can then match instruction for instruction and
  still have its stack slots in the wrong order, because VC6 orders the
  slots by how often each one is used.
- The neighbouring offsets give it away: when the function computes
  `usFirst + 2` and `usFirst + 3` from the same base, try `usFirst + 1`
  before adding a variable for it.

## Lessons from the UI layout (`Element::PlaceChildren`, 0x00584850)

- **All stack slots in the wrong order, with every instruction right:** look for variables that are declared
  once for the whole function. VC6 orders the slots by how often each variable is used in memory, and a
  variable that several loops share collects all of their uses. Declaring the share, the alignment and the
  loop pointer once took the difference from 191 instructions to 10. Loop variables that look local are the
  first ones to try. One of them was still local to its block here, and had a slot of its own.
- **A loop pointer that each branch advances itself:** in a `for` loop, the value tested at the top of the
  body was loaded again at every test. The original loads it once, with a `jmp` over that load on the way in.
  What gives this is a `while` loop with a `pp++` at the end of every branch:

  ```cpp
  while (pp != m_vChildren.end()) {
      Element* pChild = *pp;
      if (!IsPlacedInFlow(pChild)) {
          pp++;
      } else {
          ...
          pp++;
      }
  }
  ```

  VC6 joins the equal ends late, after it has chosen the registers. Other signs of it: the pointer's slot is
  loaded, increased and stored back in a register that a `for` loop would not use, or it is increased in
  memory (`add dword ptr [pp],4`).
- **A variable is kept in a register over a range of blocks only if its uses there outweigh the other
  variables used in the blocks between.** Each use adds twice the number of variables in its block, and each
  block without a use subtracts its number, all times two per loop level. So a value that is loaded again at
  every use is a few points short; fewer or lighter blocks in between, not more uses, can be the answer.
- **A float member compared with -1.0f:** read directly it becomes an integer compare with 0BF800000h.
  `fcomp` with the constant means that an inline function returned the `float`.
- **`x <= 0 ? all : x` and `x > 0 ? x : all` are laid out differently:** the first gives `jg` over the load
  of `all`.
- **A named `const float` is not the same as the literal.** `x == NOT_ALIGNED` with a `const float` changed
  registers and the inlining further on; a macro or the literal did not.
- **A total that is taken from the size of the whole** (`iSpace = Inner - iSpace`) can be added up in the
  result's own variable. With a separate total the order of the subtractions differs.
- **The order of two commuting operands** (`iOffsetX + iSize`) follows the order in which the variables are
  declared, not the order in the source. To swap the two loads, move a declaration.
- **A load with no use** (`mov dx,[esi+14h]`, the child's id) is left when the comparison it was for is
  removed late: an `if` on a global whose body comes to nothing, such as reading the same pointer again. An
  empty body, or a comparison with a constant, leaves nothing.
## Lessons from the stats menu's layout (`UI_BuildStatMenuLayout`, 0x00624dc0)

- **Right size, right calls, and only the order of a few instructions wrong at
  regular distances** (here about every 0x115 bytes) means that one cause near
  the first difference shifts all of them. VC6 appears to schedule long straight
  code in pieces of a fixed number of instructions, so one internal instruction too few
  moves every later piece. Look for the cause before the first difference and
  leave the later ones alone.
- The form that passes a float to `SetProperty` changes that number without
  changing the code. `pBar->SetProperty(id, FloatValue(UI_GetColorGreen(c)), 2)`
  counts one more than a local `PropertyValue` whose `m_fFloat` is set from the
  call. With a constant both forms count the same. Converting the sites one by
  one shows which form each of them needs: here the red part takes the local,
  green and blue take `FloatValue`.
## Lessons from the level up menu (`UI_BuildLevelUpMenu`, 0x005d90a0)

- **Two conditions that lead to one block are not always `a || b`.** `if (a) { X } else if (b) { X }` gives the
  same instructions and jumps, because VC6 merges the two copies of `X`. The scratch registers tell them apart:
  with `||` the loads for `b` continue the rotation (`eax`, `ecx`, then `edx`), with the repeated block they
  do not (`ecx` again), and everything after the merge is shifted too.
- **`lea ecx, [ebx + eax + 254h]` and `[eax + ebx + 254h]`** have the same size, so only the byte check shows the
  difference. For `m_akAttributes[i]` of the player, putting the player in a local variable before each read gave
  the original's order. There is no fixed rule: the menu's second list has the same source and the other order.
- **A constant kept in a stack slot over a loop** (`mov [esp+18h], 2` before it, `mov eax, [esp+18h]` inside)
  is not a variable. VC6 moves a few constants out of a loop by itself, and which ones depends on the helpers
  that are inlined there. Fix the calls around it instead of adding a variable.
## Lessons from the options menu (`UI_BuildOptionsMenu`, 0x005fb660)

- **The place of the test tells how a choice between two constants was written.** `dec eax; mov [w], 78h; jne;
  mov [w], 0F8h` is a `switch` with one `case` and a `default`. With `int w = 120;` before the `switch` the
  store comes before the `dec`. With a local for the tested value it is `cmp eax, 1`. With `if`/`else` or `?:`
  there is no jump (`neg`, `sbb`, `and`, `add`).
- `push ebp; mov ebp, esp` in a function without exception handling means that an inline function with
  `__asm` was expanded in it. Here it is `FloatToInt` in `PackedColor`'s constructor. The locals are then
  addressed from `ebp`, and the parameter's own slot is reused for later locals.
## A jump that passes an argument is the Processor Pack (`CriticalSection::Enter`, 0x00693f00)

- `mov [esp+4],ecx; jmp [import]` is a call with an argument, turned into a
  jump by reusing the caller's argument slot. Plain VC6, with or without
  Service Pack 5, pushes the argument, calls and returns.
- Service Pack 5 with the Processor Pack emits the jump from the same source.
  VC7.0 and VC7.1 do too, but the executable has no objects from either (see
  "The Rich header" in [toolchain.md](toolchain.md)).
- A function in the same file without an argument slot to reuse looks the same
  from both compilers (`push ecx; call; ret` in `CriticalSection::Leave`), so a
  match of a neighbour does not show which compiler built the file.
- NetImmerse code, `CriticalSection` included, was built with the Processor
  Pack and without `/G6`. Give its units `"compiler": "vc6pp"` and flags
  without `/G6` in `build/units.json`.
## Lessons from the effect values window (`UI_ShowSetValuesMenu`, 0x0061a9c0)

- **Where `fmul` stands shows whether the product is computed inside an inline function.** In
  `SetProperty(id, FloatValue(pEffect->m_fSize * 100.0f), 2)` VC6 puts the `fmul` right after the `fld`. With the
  multiplication inside the helper, `PercentValue(pEffect->m_fSize)`, the load of the other argument comes between
  the two, as in the original.
- **`mov eax, [eax*4 + table]` where the draft uses a second register** is an `int` local for the table's value:
  `int iName = g_aiMagicEffectNameSettings[i]; GetGameSettingValue(iName)`. The register that is saved this way
  shifts the choice of scratch registers for the rest of the function.
## Lessons from an element's image (`Element::UpdateImageContent`, 0x0057dca0)

- **Where a saved register is reloaded tells where an inlined function takes its
  variable.** The original had `mov ebx,[ebp-14h]` where ours kept the node in
  `edi`, and that one choice moved constants and import addresses in other
  registers far above and below. In the original `mov edi,esi` stood *before* the
  call in the inlined `GetFilename`: `Element* p = this;` comes first and the
  `for` loop has no initialiser of its own. The two forms compile to the same
  bytes as a function of their own, so a match there doesn't say which is right.
- **Real members schedule differently from a struct laid over a pad.** Six `int`
  members in the header fixed the order of loads and stores that
  `((Box*)p->m_pad09C)->m_iMinX` got wrong.
- **A getter inside a getter keeps the intermediate pointer's own register**:
  `GetTexturePoints(GetData(pShape))` loads the data again for each use, as the
  original does.
- **Getters for some reads and not for others** decide the last scratch registers.
  With `GetMaxY(this) - m_iNodeMinY` the minimum is loaded first, into `ecx`; with
  both as members the maximum is. Try each operand on its own.
- **Write the loop test the way the bounds check has it.** `GetSize() > i` in the
  loop head lets VC6 see that `GetAt`'s `size <= i` is settled, and jump past it.
- **A wrong boundary in `build/function_index.json` hides most of a function.** This
  one was listed as two. A piece that starts without a prologue belongs to the one
  before it.
## Lessons from `UI_AlchemyPlaceItem` (0x0059ac20)

- **A `test`/`jne` to the very next instruction is an `if` whose body sets a
  variable to the value it already has.** After `pTile = ...;` the line
  `if (!pTile) pTile = 0;` keeps the test and loses the store. An empty body,
  `pTile = pTile` and `pTile ? pTile : 0` leave nothing behind.
- **A property read through an inline getter (`GetInt(pMenu, key)`) gives a
  different register order from the same read written out**, because the key is
  a parameter of its own. One such read moved every scratch register up to the
  end of the function: 1,362 differing bytes became 25.
- **A constant store that comes before a load it does not depend on** was made
  by an inline setter (`SetTileType(pTile, 4)`). Written as a plain
  assignment, VC6 moves the load ahead of it.
- Four nearly equal blocks can be four copies in the source. Here an inline
  function for them used up the inlining budget, and one copy reads
  `pTile->GetItem()` where the others use the local.
## Lessons from `MapTextureManager::ShiftCells` (0x0041e100)

- **Counters declared at the top of a function, `int i = 0; int j = 0;`, are
  not the same as the counters of each `for`**, even when every loop sets them
  again. Counters declared in the loops get a stack slot of their own per
  loop. Shared counters keep one slot for the whole function.
- **The dead `= 0` counts as well.** It leaves no instruction, but without it
  VC6 inlined one call fewer in the last loop. Try it when everything matches
  except the last inlined call.
- A smart pointer's `operator=` that calls its base class's `operator=` is one
  inline level deeper than one with its own body, and VC6 then calls it
  instead of inlining it.
## When early smart pointers are called and later ones are inlined

In `MenuInputController::UpdateWorldPointer` (0x0058f810) the first two
assignments to one smart pointer call `operator=` (0x00471b00), the third is
inlined but calls `DecRefCount`, and a one-line getter near the end is a call.
No cast is needed for that. It comes from the nested share: every assignment goes
through an inline setter, and the share of the first ones is small because many
inline calls are still to come.

- **Count what is missing with a probe.** Add `iSum = Fill(iSum);` N times near the
  end, where `Fill` is an inline function that adds 1, and try every N. The function
  matched with exactly 28. Then replace the probes with getters for fields the code
  reads anyway, one group at a time, until N is 0.
- **Integers from an inline getter, not floats.** `(int)p->m_fCursorX` inside the
  getter keeps the original's order of loads around `__ftol`; a getter that returns
  the float stores it first.
- **A real `cmp` of a variable that can only hold two known constants.** VC6 works out
  `int i = -1; if (c) i = 3; if (i == -1) i = 4;` beforehand and leaves `neg/sbb/add`.
  Testing it through a `const int&` to the variable keeps the compare.
- **`break` that skips a check after the loop.** `if (!pNode && ...)` after the loop is
  tested again on the way out of a `break`. With a `bool` set before the `break` and
  tested after the loop, VC6 jumps straight past it and the `bool` disappears.
## Lessons from the preferences menu (`UI_BuildPrefsMenu`, 0x00600fd0)

- **In a long straight stretch VC6 reorders 81 instructions at a time.** Its
  last pass takes a block without jumps in groups of 81 instructions, counted
  from the start of the block. A `push`/`mov` pair that is split by the end of
  a group stays in the order it was written. So one `push 0x20; push fn; xor;
  mov cx` among many `xor; mov cx; push 0x20; push fn` is not a different
  statement: it marks the end of a group.
- **Two or more such places that are wrong together mean one instruction too
  many or too few before them**, even when every instruction is there. To
  measure it, add `n` plain stores at the start of the block and try each `n`.
  The `n` that puts the places right gives the difference: 81 less the
  instructions added, including the load of the stored constant.
- **The invisible one is a rounding step.** `(f + 1.0f) * 90.0f` written in
  one expression keeps a step between `fadd` and `fmul` that emits nothing but
  is counted. An inline function that returns the sum has no such step:

  ```cpp
  static inline float DifficultyAboveMinimum() {
      return g_pWorldController->m_fDifficulty + 1.0f;
  }
  (int)(DifficultyAboveMinimum() * 90.0f)
  ```

  The reverse also happens: `(fDelay / 2.0f) * 100.0f` in one expression has
  the step, and a local for the first half removes it.
## Lessons from the quick keys menu (`UI_BuildQuickMenu`, 0x006067b0)

- **The same constant stored to two members, with the next call's `push`
  between the stores,** comes from two inline setters
  (`SetWidthProportional(pMenu, -1.0f); SetHeightProportional(pMenu, -1.0f);`).
  Two plain assignments, a chained one or one setter for both keep the stores
  together after the `push`.
- **A parameter that is loaded before the first call although it is first
  tested after it** was copied to a local at the top of the function.

### Load-order includes move again when a header changes

Register ranking in a function with an inlined helper follows the front-end
size of the unit. A change to `ui.h` (new member names, a bool return) flipped
two reloads at a join in `AttributeSpellEffect`, `SpellEffectEvent` and
`LoadSaveGameRecords`: every one of them previously matched. One include the
file has a use for (or the load-order include it already had, swapped for a
different header) restores it; for the last two `action_data_copy.h` does.
Try the includes before reshaping the source: none of four source reshapes of
`IsCellNearStart` worked, while a single include did.
## Lessons from `Script::ResolveReferences` (0x004fdb00)

- **A case can be somewhere else in the source than in the compiled code.** When a block ends in a jump to
  another block that nothing falls into, VC6 moves that block up behind the jump, after it has assigned the
  registers. `SetPCFacRep` looks as if it falls through into the other faction commands. In the source it is
  `iOffset += 4; goto ResolveFaction;` and the faction commands come much later, before `SetFactionReaction`.
- **The scratch registers tell where the block was.** VC6 hands out `eax`, `ecx` and `edx` in turn, block by
  block in source order. Write down for each `case` the register it starts with and the one it ends with. In a
  matching order every start follows the end before it. A block that breaks the chain where it stands, and
  closes a gap where a later `case` starts one register too far, belongs in that gap.
- Blocks of a `switch` with equal code and equal registers are merged without a trace. Splitting off
  `case`s can therefore seem to help (one split left a single instruction different here). Before you keep
  such a copy, check if one move of the whole block explains the same differences.
## Measuring how much inlined code is missing

When a long function matches up to a certain inlined call and is inlined too deeply
after it, the source has too few or too small inline helpers. Measure both before
guessing at names:

1. Put N calls of an empty `static inline void Probe() {}` ahead of the place and try
   every N. This changes only the number of sites that share the budget.
2. If no N fits, give the probe a body that disappears, `if (i) { ... }` called with 0,
   and vary its length. This spends budget without adding code.

Then replace the probes with helpers the code would really have. `UI_BuildVideoMenu`
(0x006372a0) needed about eleven sites of a certain total size ahead of its OK button
and none after it. The helpers for the row under each slider, for the proportional
width and for the flow direction add up to that.

The end of a string's constructor shows whether calls follow it. With a
`std::vector<std::string>` still to be destroyed, the last inlined constructor ends in
`mov ebp,[ebp+4]; add ebp,eax; mov byte ptr [ebp],0`, and the vector's loop calls
`_Tidy(true)` for each string. With inline calls after it in the source, even empty ones,
it ends in `mov byte ptr [ecx+eax],0` or calls `_Eos`.
## An address computed before the next call comes from an accessor

In `UI_BuildStatMenu` (0x006241c0) two statistics of the player are compared:

```
call GetMobilePlayer
lea  ebx, [eax+26Ch]      ; the address of the first statistic
call GetMobilePlayer      ; only then the second player
```

With `GetMobilePlayer()->m_akAttributes[2].GetCurrent()` VC6 keeps the player and
adds the offset later. The original calls inline accessors that return a pointer,
`GetMobilePlayer()->GetAttribute(2)->GetCurrent()`. The same accessors decide whether
a member's address is made with one `lea ecx, [eax+2B4h]` or with `mov` and `add`.
## A parameter loaded at the entry, long before its first use, was copied

`UI_BuildBarterMenu` (0x005a2f00) loads its parameter into `esi` in the fourth
instruction and uses it 80 instructions later. Used directly, the parameter stays
in its stack slot until then, other values take `esi`, and VC6 cannot reuse the slot
for temporaries, so the frame grows by one slot. `Element* pMenu = pExisting;` as the
first statement gives the early load, the registers and the frame.

## Lessons from the race and sex menu (`UI_BuildRaceSexMenu`, 0x00609890)

- **A late local that goes to a slot of its own, while the original puts it in an
  earlier one (here the parameter's)**, is the same variable as an earlier local
  that was spilled there. One `pButton` holds the arrows beside the head and the
  OK button; with a second variable for OK, its slot and those of the string
  temporaries after it change places.
- **Three strings built at different depths**, each later one expanded further, are
  decided by the inline calls between them, not only by those ahead of the first.
  Here one is needed between the texts of the Back and OK buttons, an inline getter
  for the setting's text, and a few after the list of races, the setters for the
  proportional size.

## Lessons from the repair menu (`UI_ShowRepairMenu`, 0x0060d580)

- **The order of neighbouring reloads follows the order in which the variables were numbered.** At the end of a
  block VC6 reloads the variables it had put on the stack, lowest internal number first. Constants and addresses
  get the first numbers. The ones that are not worth a register give theirs back, and the named variables take
  those in the order in which they first appear. Variables of inlined functions come after all of them.
- So when three `mov reg, [esp+x]` at the end of a loop are right except for their order, look at where the
  variable that is reloaded too early gets its value. Here `pStacks` had to come after `j`. Setting it with
  `pStacks = player->GetItemStacks(); pStacks->GetFirst();` gave it an early number. An inline helper that does
  both and returns its own local gave it a late one, with the same instructions.
- The numbers that are given back depend on symbol numbers modulo 64, so one more or one fewer declaration
  before the function can swap the same reloads. Settle the source first, then the includes.

## Lessons from setting up animations (`Reference::SetupAnimation`, 0x004e6220)

- **A pointer that is loaded again at each use, where the original loads it once
  and keeps it:** in a large function (100 blocks or more) a variable that does
  not fit in a register for its whole life is split by regions. VC6 walks the
  blocks and lets each join the region of a block that jumps to it, and it puts
  reloads on the border between two regions. So the order of the jumps into a
  branch decides which region the branch joins. These two lines are the same
  condition and give the same jumps, but not the same registers:

  ```cpp
  if (a || b || c) goto shared;              // falls into own: three loads
  own: ...

  if (a || b || c) goto shared;
  else goto own;                             // one load, kept to the end
  own: ...
  ```

  With the single load came the right stack slots, because a variable with fewer
  loads ranks lower in the frame. When slots and one register differ together,
  solve the register first.
- **A warning at the end that two tests reach**, one directly and one through
  `test ptr, ptr; je`, is the `else` of the second test: the first `if` has no
  `else` and leaves the pointer null.
- **Two arms of an `if` that begin with the same load** have it moved in front of
  the jump only if both arms chose the same scratch register. Each inline getter
  that returns the value moves that choice on by one, so `GetKeyframes(p)` in
  place of `p->m_pKeyframes` earlier in the branch decides whether the loads join.
## Lessons from clicking an item to repair (`UI_RepairClickItem`, 0x0060e260)

- **`fild [max]; fcomp [charge]` can come from `charge >= max`.** With an `unsigned short` on one side VC6
  converts that side first whichever way the comparison is written, so the jump does not show the order. The
  integer loads do. `if (pData->m_fCharge >= pEnchantment->m_usMaxCharge)` loads the pointers to `m_fCharge`
  before the `mov cx, [max]`, and `max <= charge` loads them after it. This needs the enchantment in a local or
  the limit from an inline getter. With `pObject->GetEnchantment()->m_usMaxCharge` inside the comparison the
  charge is read before the call.
- **Two locals with each other's stack slot can be one variable too many.** Three tile lookups that follow each
  other used one `pTile`. Giving the later ones their own names swapped the slots of the tile and the player.
## Lessons from updating the sounds (`DataHandler::UpdateSounds`, 0x0048b000)

- **A variable that gets no register at all, where the original keeps it in one for half a loop,** can depend on
  how a condition is nested. In a long function VC6 splits such variables by regions, and a block joins the region
  of one of the blocks that jump to it. `if (a && !b && p->buffer) { buffer = p->buffer; ... }` put the code after
  it in the first test's region. `if (a && !b) { buffer = p->buffer; if (buffer) ... }` has the same tests and
  jumps, but the code after it joins the last one's. That gave every other variable in the loop its register back.
- **One `push` too late before a byte argument** (`xor ecx, ecx; mov cl, [eax+51h]; push eax` instead of
  `push eax` first) was a wrong parameter type. The callee takes an `unsigned char`, not an `int`. Other callers
  matched with either type, so a callee's declaration is worth a second look even when it is already in use.
- **`fld [height]; mov edx, [esi+4]; fmul [k]`** has `GetHeight()`. With `m_fHeight` the `fmul` follows the `fld`.
- **Two orders for the same inlined distance,** x squared first or last, came from one function in three loops.
  Which loop gets which depends on how many inlined getters and locals come before it, so get everything
  else right first and then look at the getters.
- `push` of an address in `.bss` where `""` is expected, and not the program's shared empty string, is a named variable.

## Lessons from the sky and fog colours (`WeatherController`, 0x0043e000)

The function does the same colour blend eight times, with small colour operators that return by value.

- **The stack slots of the temporaries show where a statement ended.** VC6 gives every temporary of one statement its
  own slot and uses the slots again in the next statement. The original needs five colour slots. Written as
  `a + (b - a) * f` in one statement the blend needs eight. Three statements (`kChange = b - a; kChange *= f;
  kColor = a + kChange;`) need five. Compare the frame size first, then list the slots passed to each call.
- **A result that is multiplied from one slot into another** (`fld [3c]; fmul; fstp [30]`) is an assignment to a
  variable declared earlier, followed by `*=`. Declaring the variable with the difference multiplies in place.
- **The order of the calls in `b() - a()` depends on what is around it.** Alone it calls `a` first, and so does
  `f * (b() - a())`. `(b() - a()) * f` calls `b` first. None of the ways to write the operators changed that.
- **Where the copies turn into calls counts the inline calls.** A constructor inside an operator gets a share of the
  budget, and each inline call later in the function lowers that share. Here it took exactly one more inline call
  between the sky and the fog half: the fog has its own `kChange`, and declaring that calls the empty constructor.
- **A plain `float` with the lowest slot, used in every block,** was declared once before the first block. Declared in
  each block it took a slot further up.

## Lessons from the map menu (`UI_UpdateMapNotes`, 0x005e99c0)

A very long function can have every instruction and every stack slot right and still turn `[eax+ecx+4]` into
`[ecx+eax+4]`. The cause is how many symbols the function has, not how that line is written. The rules below were
read from the compiler's back end (C2.DLL of SP5).

- **Operands of a sum are sorted by a key, largest first.** A subexpression with more registers comes before a plain
  variable. Between two plain variables the key is a hash of the compiler's symbol number: the low 10 bits for a
  variable the optimizer made (the running offset of `v[i]`), the low 11 bits for an ordinary temporary. When a
  number passes a multiple of 1,024 the order turns around. Here the row's offset had to be just past 0x1000 and the
  column's just below it, so the source was about 90 symbols short.
- **What adds symbols:** named locals, and the locals and temporaries of inlined functions. Declarations without
  code don't. A struct that is declared and then assigned (`PropertyValue kValue; kValue = ValueOf(x);`) adds about
  seven, a plain local one or two. A small inline helper used thirty times is therefore the place to look. Try each
  way to write its body before touching the loop.
- **A statement also raises the inlining budget.** Dummy variables moved the numbers too, but they let one more
  `basic_string::assign` inline further down.
- **Fields of one object are told apart only while there is room.** VC6 stops giving fields their own entry when
  variables plus fields reach 1,024. After that a store to `p->a` also discards a known `p->b`, and the end of the
  function loads values again (`mov eax,[edi+20h]` where the original has `mov eax,ecx`). Named locals use up this
  room, struct temporaries hardly do.
- **Sixteen wrong stack slots came from variables shared too much or too little:** one end iterator per loop, but one
  `pRow` for the loop that builds the pictures and the one that sets the fog of war.
- **`continue` or a nested `if` decides the registers after a loop body** in functions of 100 or more blocks. A block
  joins the register region of the first jump to it that still has a free register, and `continue` comes first.
- **A property key copied into a local first** (`kKey = *(PropertyKey*)&g_id; p->GetProperty(kKey, ...)`) doesn't take
  a turn of `eax`, `ecx`, `edx`. Passed directly it does, and every later scratch register moves by one.
- **`++it, i++` in a `for`** gives `add ebx, 4` before `inc ebp`. The other order gives the other.
- **`first = v.begin(); it = first;`** before a loop that erases keeps `it + 1` from becoming a variable of its own.
