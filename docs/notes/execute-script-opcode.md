# executeScriptOpCode (0x00505770): inline budget, frame layout and what was tried

Working notes for the largest game function. Not normative; the reusable rules are in
docs/vc6-idioms.md ("The inlining budget", "Which variable is the base in `p[i]`").

## The inline budget, logged (not estimated)

Measured with a private copy of the VC6 RTM `C2.DLL` (12.00.8168) patched with
logging hooks; the stock compiler is never modified. The hook set follows the
SP4 (12.00.8804) one described by gta2_re (`Scripts/inline_budget`); every
address was re-derived for 8168 by reading our DLL:

| what | 8168 address |
| --- | --- |
| driver (sets total = caller size, budget = clamp(2*size, 1000, 35000)) | 0x1072e7fb |
| recursive walker `InlineCalls(ctx, depth, budget, flag)` | 0x1072d288 |
| per-site decision (depth, `size > budget`, `total > 35000`) | 0x1072d7fe..0x1072d837 |
| accept / spend / `total += size` | 0x1072d857..0x1072d87a |
| nested walk with `budget / sites_left`, then `budget -= used; total += used` | 0x1072d957..0x1072d998 |
| running total | 0x1079f234 |

Objects built by the patched copy are byte-identical to the stock compiler's
(timestamp masked) for script_opcode, mobile_actor, script_compiler,
data_handler, ui_manager, mob_manager and reference. A simulator of the rule
reproduces all 515 logged decisions in those units, including budget, total
and sites_left at every site.

The rule (8168, same as SP4):

- total starts at the caller's front-end size; budget = clamp(2*size, 1000, 35000);
- a site is refused if depth > 8, or (not `__forceinline`) if `size > 40 && size > budget`
  or **total > 35000**; a by-value class argument built in place is skipped;
- on accept: `size > 40` spends budget; total += size (free callees too); the callee's
  sites get `(budget - size) / sites_left`; afterwards `budget -= used; total += used`,
  so a nested callee bigger than 40 counts twice in the total.

## What decides this function

- Caller size 30063 (baseline): the budget is already clamped at 35000. The cut-off
  is the **running total**, not the budget. Once total > 35000 every later site is
  refused, free ones included.
- The original crosses 35000 inside Move: IsPlainWorldReference is expanded there, its
  nested IsBlocked/GetBaseObject are calls (0x50e390, 0x50f580), and so is every later
  inline (SetLocalTranslate, GetVelocity, GetDeltaTime from MoveWorld on, the empty
  NiPoint3/NiMatrix3 constructors folded at 0x50f440, std::string::operator= in
  ShowRestMenu through the import table). So the original's total before that site was
  in (35000 - 69, 35000].
- Baseline ours: 32929 there; ours only crosses inside ShowRestMenu's string assignment.
  ShowRestMenu is not a nested-share problem: the assignment is a top-level site.
- With the cut in the right place, every later inline is a call by itself, so the
  `*OutOfLine` declarations and the stand-in classes (PointArgument, ScriptPoint,
  MatrixArgument, ScriptFollowConfig, ScriptTravelConfig, the declared-only
  ActiveMagicEffectIterator) were not needed. They are all gone now (see below).

## Getting the total there

Measured contributions (total at Move's IsPlainWorldReference):

| change | total |
| --- | --- |
| baseline | 32929 |
| getters proven by this unit's out-of-line copies, before Move: GetSceneNode, GetNPCInstance, SetAIBehaviorState x2, GetLocalRotation, GetLocalTranslate, GetDeltaTime x3 | 33162 |
| AudioController::GetEffectsVolume(0) (0x50e410, called in PlayBink) for the six sound sites; GetPlacement for the 14 position reads; SquareRoot (0x50dff0) for the three distances | 33734 |
| GetNonDynamicData x6, GetReference x2 (both called after the cut) | 33938 |
| one helper for the sound commands' target reference (x5) | 33994 |

All of these give the same code in every case before Move. A member getter costs 23
and +2 in the caller, so +25 per field read turned into a getter.

Front-end size of constructs (VC6 RTM C1XX, measured): a call +6, a field read +4, a
named temporary +5, `p != 0` instead of `p` +2, braces around a case +2, extra
parentheses +1, a ternary 11 less than if/else, `(void)0;` +2, an unused initialised
local +4, `if (0) { x = k; ... }` +9 and +4 per statement (dead code still counts).

The last ~950 came first from a dead-code probe (probe only, never pushed) and then
from real code: GetFloatParam reads its operand type and the local variables through
small accessors (GetParamType, GetLocalShort/Long/Float; about 600 over its 10 inlined
sites, plus about 220), and IsMobileActive reads the reference through GetReference()
(+50). The probe is gone.

## Stand-ins replaced by real code (total at the cut: 34989)

Each step was checked with the stock compiler (cases, registers, frame slots) and a
full build (23273/23273):

- IsPlainWorldReference: one non-static inline with the matched body. Move expands it;
  its GetBlocked/GetBaseObject are then calls, and the later commands call the
  out-of-line copy (0x004f7210, matched from object_type_checks.cpp).
- The 28 `*OutOfLine` getters became inline getters on the real fields, and their
  COMDAT names are mapped in symbols.json to the original out-of-line copies.
  T is unchanged: a site after the cut is refused without adding to the total.
- ScriptPoint, MatrixArgument, ScriptFollowConfig and ScriptTravelConfig became NiPoint3,
  NiMatrix3, AIFollowConfig and AITravelConfig. Their empty inline constructors
  (implicit for the configs, through the NiPoint3 member) are called after the cut,
  folded at 0x0050f440. This lowered the caller size by 23: the derived-to-base
  conversions had front-end cost.
- PointArgument: assignments are NiPoint3::operator= (inline, a call after the cut).
  The copies the original makes by call even where budget remains are by-value
  arguments. **VC6 never inlines a constructor that builds a by-value argument**
  (the log shows SKIP for it, copy or converting). The by-value type is the game's
  Vector3 with a converting constructor from NiPoint3 (0x0040a7e0 out of line):
  cellChange, the attached orientation/position setters, PlaceAtMe's and Drop's
  locals, MoveWorld's velocity. A NiPoint3 copy constructor would give the same
  calls, but it adds copy sites to Move's by-value temporaries (`kDelta = f * v`)
  and pushes the total past 35000 (+130 or more) before the cut. So the original's
  NiPoint3 has no user copy constructor.
- ActiveMagicEffectIterator: real inline bodies (std::list iterator shape) in place of
  declared-only members. They are only used after the cut.
- AudioController::GetEffectsVolume: inline here (audio_volume_getters.cpp keeps the
  out-of-line copy). IsMobileActive uses GetDisabled(), GetFloatParam GetFloatValue().

Left as they are: ScriptNode (a local view of NiAVObject: rotation pointer at +0x2C,
translate at +0x30). NiAVObject.h only forward-declares NiPoint3 to keep `_$E`
numbering stable in its nine includers. The local Font declaration (no header yet).

## Failed or rejected attempts

- Nested-share explanation for ShowRestMenu: refuted by the log (top-level site).
- Inline SetBountyKey wrapper; earlier identity probes (BudgetProbe): no effect, probe only.
- ScriptVariables accessors inside GetFloatParam: no evidence (matched code reads the
  arrays directly), not used.
- Script::GetShortValue/GetLongValue/GetFloatValue inside GetFloatParam: they carry
  bounds checks the original's code does not have.
- Empty `case X: break;` labels: the original's jump table has 280 targets = our 279
  cases plus default, so there are none.
- fDY spill in PlayLoopSound3D/VP, first round: named locals, a struct, operator-, a
  Sub2/Length helper, a shared float, double: none spill one value across the null-check
  branch. Second round (standalone screening, 1 s per compile): 120 cases of three float
  deltas in one function never spill, so there is no per-function x87 count limit; a
  function-scope fDY, `NiPoint3 kDelta = a - b`, a free `Length(const NiPoint3&)`, by value,
  by pointer, and the sum written in the case all keep three values on the stack.
- AddTopic with a `MobilePlayer* pPlayer` local: moved the round-robin picks the wrong way.
- ChangeWeather written as a nested if: no change.
- ModFactionReaction as `== 0`, with braces, `if (DAT) break;`, `SetObjectModified(1)`:
  all still cross-jump into ChangeWeather.
- ModRegion address order (`[ebx+esi]` wanted): `*(p + i)`, `i[p]`, the buffer cast in
  place, `(unsigned char)pcBuffer[i]`, the counter declared first, Region and buffer
  locals swapped, a function-scope counter: all give `[esi+ebx]`. Standalone, every
  loop shape (for/while/do, int/unsigned/short counter, buffer in a register, spilled
  or address-taken, any use count) gives `[i + buffer]`, so the order comes from the
  surrounding function.
- ShowRestMenu nested-share test: refuted (the string assignment is top level).
- ModRegion, after the counter became function scope: indexing pcBuffer directly (four
  spellings), the chances local declared before the region, and `int i` declared
  before pcBuffer or first in the function: all still `[esi+ebx]`.
- Unlock, LoopGroup, PlayGroup, SetScale with the early `break`s turned into nested
  `if` blocks: no change in the tail merges.

## Fixed with the cut in place (probe state)

| case | what fixed it |
| --- | --- |
| SetAngle | MoveWorld as if/else: its tail merge into Move becomes cost-checked (22) and raises Move's cost field, so SetAngle's 19-byte tail merges there as in the original |
| GetPCVisionBonus, GetStrength | AddTopic through a named `Dialogue* pTopic`: one round-robin pick fewer |
| GetFactionReaction, GetPCCell | `Faction* pFaction` local: pick order |
| ShowRestMenu | the owner read twice through `pItemData->m_pOwner` (no `pOwner` local), and the crime type stored after the timestamp |
| AIWander | one function-scope loop counter `int i` for all the loops |
| ForceGreeting (frame slot) | `int iIndex` at case scope: an address-taken local's slot lives for its lexical scope, so it no longer shares `iSavedCounter`'s slot |
| PlayLoopSound3D/VP, CellUpdate | `Vector3 kDelta; kDelta.Set(dx, dy, dz); kDelta.Length()` with `Length()` inline as `d = x*x; d += y*y + z*z; return sqrt(d)`: only an inline member reading the components through `this` spills y across the branch exactly as the original does (found by screening 90 shapes standalone) |

State then: 278 of 280 cases identical, registers identical in 277, all 713 frame-slot
operands identical. Size 34934 (original 34930).

## The last differences (all fixed: the function matches, 34930 bytes)

| difference | what fixed it |
| --- | --- |
| Unlock and ModFactionReaction tail merges | ModFight repeats its set-modified tail in both branches, as ModHello does; that gives the original's merge targets for both |
| total at the cut moved past 35000 by that change | IsMobileActive reads `m_pReference` directly, and Face drops its one-off ActionData local (-59) |
| five console messages named the wrong command (masked by the case compare, found by a raw byte compare) | ScriptRunning, CellChanged, MenuMode, SameFaction and PCExpelled index `g_akScriptFunctions` with their own opcode |
| Disable's else merged into the wrong block | Enable's inner switch written with `default:` last |
| ModRegion `[esi+ebx]` instead of `[ebx+esi]` | a counter `int iWeather = 0;` initialised at the top of the function (see below) |

Total at the cut in the final source: 35000 (accepted; the site after it is refused).

## Base and index order in `[a+b*1]` (C2 8168, read from the DLL)

- Address matcher 0x1071ca71 (ecx = context, edx = tree): the first leaf goes to edi;
  when another leaf arrives, `mov ebp,edi; mov edi,new` (0x1071d2d6, 0x1071d448), so the
  leaf visited last becomes the index. The memory operand is built by 0x10701676
  (base = ebp, index = edi) at 0x1071d61d; the encoder is 0x10736193.
- A logger on 0x1071d61d (private copy, output identical to the stock compiler) shows
  the operand record `[op+0x14]` with a number at `+0x1c`. For two variables, the one
  with the higher number is the base. The numbers follow first use in the function: an
  initialiser counts, a bare declaration does not.
- Ours had i = 0x7b6 (first used in a loop far down) and pcBuffer = 0xb (set at the top),
  so i was the base. `int iWeather = 0;` above `pcBuffer = Get()` gives the counter 6 and
  the buffer 0xc, which is the original's `[buffer+index]`. Standalone check: only the
  initialiser placed before the buffer's assignment flips the order.
- Temporaries do not follow this rule (AIWander's byte store: base i 0x7b6, index a temp
  0x260f), and an address-taken buffer flips it standalone but not in the full function.

Failed before that (all still `[esi+ebx]` in the full function): the buffer address taken
(dead, or really escaping through a call); `*(p + i)`, `*(i + p)`, `i[p]`; a case-local
counter (declared in the case, in the `for`, or before the chances local); the counter
declared first in the function without an initialiser; the sarr2 shape and a global
reload, which flip standalone only.

## Cross-jump rules (8168, logged)

Logger hooks (private copy only): CrossJump 0x1073fef5 (ecx = jumper, edx = target),
per-instruction size 0x107400ce, cost 0x10740114, merge 0x10740181. The pairing routine
0x1073d0c1 walks a label's predecessor list ([label+0x1c]; entry next [e], jump [e+0xc],
marker [e+0x10]; jump line word [jmp+0x10], cost field word [jmp+0x12]).

- The list head P0 is compared with each later candidate whose marker < pass; a failed
  compare marks the candidate; a finished P0 is marked -1.
- If a's first unmatched instruction is an unconditional jump (or kind 0xf) the whole
  block merges with no cost check; else if b's is, the pair is swapped; else
  cost = sizes of the matched instructions (stop at >= 20) + max(a.cost, b.cost); merge
  only if cost > 20, then b.cost = max(20, cost + b.cost). Repeated merges into one P0
  grow its cost field (21, 63, 147, 315, 638), after which even a one-call tail merges.
- Small blocks (encoded size <= 20) are copied back over jumps later, so many merges
  into a hub do not show in the final code.
- List order is reverse creation order, except jumps threaded after codegen, which are
  re-added at the head in ascending source order (then-branch jumps over an else to an
  endif followed by `break`, and some breaks in inner switches or loops).

## Register allocation (8168, logged)

- Local picker 0x10734e4b; round-robin cursor 0x1079d710 over eax ecx edx esi edi ebx ebp,
  reset once per function at 0x1073362d. A temp's register depends on the number of
  round-robin picks earlier in the function (mod 3), so a named local that removes one
  pick shifts later cases.
- The byte-compare split (`mov al,[mem]; test al,al`) has its own cursor 0x107ac2dc.
- Colour pass: select 0x10716715 (class in [esp+0x10], scores 0x1079d868, class tables
  0x107a0a14); the logged run shows only integer-class live ranges, so x87 placement is
  not decided there.

## Frame layout (VC6 stack packing)

- Every aggregate temporary ($T) gets its own slot; named locals in different cases
  share. Two locals share a slot only if sizes are within 2x. Smaller objects lower;
  equal size: more uses lower, then declaration order.
- Fixed: GetAngle reads through by-value temporaries; PlaceItem/PlaceItemCell's unused
  local is a 12-byte point.
