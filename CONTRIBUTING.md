# Contributing

Thanks for helping. Every function matched is a small piece of Morrowind preserved for good.

## Ground rules

* You must own a legitimate copy of Morrowind GOTY (Morrowind.exe 1.6.1820).
* Submit only code you wrote. Never commit game files, executables, assets, or bytes copied out of the binary. CI rejects `.exe`, `.dll`, `.bsa`, `.esm`, `.obj` and similar files.
* A function counts only when `tools/build_and_match.py` reports `OK` for it. Mention that output in your pull request.
* Keep to C++ that Visual C++ 6.0 accepts (C++98, pre-standard library).

## Setup

See [docs/toolchain.md](docs/toolchain.md) for Visual C++ 6.0 under Wine. Then:

```sh
export MW_IMAGE=/path/to/Morrowind.exe
export MW_MSVC_ROOT=/path/to/VC98
python3 tools/check_image.py
```

If `check_image.py` rejects a genuine 1.6.1820 copy (for example the GOG release), open an issue with the output of `python3 tools/check_image.py --print`. Those are hashes only, so they are safe to share.

## The loop

1. **Pick a function** from `build/function_index.json`, or open an issue to claim a whole class or file.
2. **Read it:** `python3 tools/diff_function.py 0x00401040`
3. **Write it** in a file under `src/` and add it to `build/units.json`.
4. **Compare:** `python3 tools/build_and_match.py --only src/your/file.cpp -v`
5. **Diff and iterate:** `python3 tools/diff_function.py 0x00401040` (add `--source src/x.cpp --name <decorated name>` before the function is in units.json)
   Or let `python3 tools/find_matches.py src/your/file.cpp --apply` find and verify every function of a file at once.
6. When the tool says `NAME`, the bytes already match but a reference (a vtable, global or string) needs a name. The tool prints the original address. Check that it makes sense, then add it to `build/symbols.json`.
7. Open a pull request.

Status codes: `OK` match · `DIFF` bytes differ · `NAME` matches but a reference is unnamed · `MISS` the symbol is not in the object (the tool lists the names it does define) · `ERR` build or tool error.

## Worked example: the first class in the binary

The first functions in `.text` belong to a small class with a vtable at `0x00746464` (one slot, pointing at `0x00401040`) and two floats:

```
00401000  ctor(float v): this->vtbl = 0x746464; this+4 = v; this+8 = v; ret 4
00401020  dtor:          this->vtbl = 0x746464; ret
00401030  getter:        return this+4
00401040  virtual:       return this+8 < 0.0f ? 0.0f : this+8
```

The matching source, now in `src/game/statistic.cpp` (`Statistic` is a working name):

```cpp
// src/game/statistic.cpp
#include <mw/common.h>

class Statistic {
public:
    Statistic(float value);
    ~Statistic();
    float GetBase() const;
    virtual float GetCurrent() const;
private:
    float m_base;     // +0x04
    float m_current;  // +0x08
};
MW_ASSERT_SIZE(Statistic, 0xC);

Statistic::Statistic(float value) {   // not an initializer list: VC6 then stores the vtable first
    m_base = value;
    m_current = value;
}
Statistic::~Statistic() {}
float Statistic::GetBase() const { return m_base; }
float Statistic::GetCurrent() const { return m_current < 0.0f ? 0.0f : m_current; }
```

`build/units.json`:

```json
{
  "source": "src/game/statistic.cpp",
  "module": "game",
  "functions": [
    {"address": "0x00401000", "name": "??0Statistic@@QAE@M@Z"},
    {"address": "0x00401020", "name": "??1Statistic@@QAE@XZ"},
    {"address": "0x00401030", "name": "?GetBase@Statistic@@QBEMXZ"},
    {"address": "0x00401040", "name": "?GetCurrent@Statistic@@UBEMXZ"}
  ]
}
```

`build/symbols.json`: `"??_7Statistic@@6B@": "0x00746464"`

The float constant `0.0f` does not need a name. The tool checks that the original's pointer leads to the same four bytes.

The whole file (16 functions) now matches; see `src/game/statistic.cpp` for the rest of the class. These four match with VC6 12.00.8168 and the default flags. The first attempt used an initializer list (`: m_base(value), m_current(value)`), which made VC6 store the fields before the vtable pointer. Moving the assignments into the constructor body fixed the order. `diff_function.py` shows this kind of difference at a glance.

## Source files under src/tu/

Most of Morrowind's source files include NetImmerse headers whose static
initialisers register .nif loaders, so each file ends with a block of them
(see `include/ni/NiRegisterLoaders.h`). `tools/scan_initializers.py` found
962 such blocks; each became a file `src/tu/tu_<address>.cpp` holding just
that block, already matched. The code right before a block belongs to the
same original file: decompile it into that file, and rename the file once
you know what it is (update its `source` in `build/units.json` too).

## Changing a shared header

VC6 numbers compiler-generated functions (static initialisers such as
`_$E123`) per file, so editing a header that many files include can renumber
them although the code is unchanged. Afterwards run
`python3 tools/rederive_units.py <files> --apply`: it re-finds and re-verifies
every function of those files and keeps the old entries of any file that
would lose a match.

## VC6 idioms that decide a match

Same logic, different bytes: these source shapes are what the original used.

* **bool results.** `return x ? true : false;` gives a bare `setne al`;
  `return x != 0;` gives `neg/sbb/neg` or `xor` + `setne`.
* **Testing one flag bit.** `bool b = (m_uiFlags >> 11) & 1; if (b)` gives
  `shr; test cl,1`; testing `(m_uiFlags & 0x800)` directly gives `test dh,8`.
  In a function with an exception frame (or when the bool must live long),
  a bool local gets spilled to the stack; an inline getter such as
  `bool GetSharedStrings() { return (m_uiFlags >> 3) & 1; }` keeps the
  `shr; test dl,1` without the spill.
* **Clearing a small struct.** `memset(&s, 0, sizeof(s))` gives
  `add ecx,offset` followed by stores through ecx.
* **A search that preloads 0.** `T* pResult = 0; for (...) { if (...) { pResult = p; break; } } return pResult;`
  (a `return` inside the loop reloads the element instead).
* **Keeping a value in a register across a call.** Hold it in a local
  (`NonDynamicData* pNDD = g_pDataHandler->m_pNonDynamicData;`), or VC6
  evaluates the call's arguments first and reloads afterwards.
* **Float locals stay on the x87 stack.** `float fWalk = GetWalkSpeed();
  float fSpeed = fWalk * (...);` gives `fmul st,st(1)` and a later
  `fstp st(0)`; writing it as one expression gives `fmulp`.
* **Setting a flag bit in memory.** `m_usFlags |= 1` on a 16-bit field gives
  `or byte ptr [x],1`; the same on an 8-bit field gives a load, `or` and
  store. Check the field width when a flag update doesn't match.
* **Where a 0 is set.** Declaring `Cell* pCell = 0;` before or after a call
  moves the `xor esi,esi` accordingly.
* **A function the original calls rather than inlines** must not be defined
  in the same file as its caller: VC6 /Ob2 inlines anything small that it
  can see.
* **VC6's STL.** The UI keeps an element's children in a `std::vector`
  (`+0x18`: allocator, then first/last/end) and its properties in a
  `std::map` keyed by a 16-bit property id; using the real containers
  reproduces the inlined `erase`/`find` code (see `src/game/ui_element.cpp`).
  TES3's own linked list (head at +4, an iteration cursor at +0x10) is not
  the STL one. Open question: most of the exe's `_Tree` helpers (e.g.
  `_Lbound` at 0x58bf60) contain no `_Lockit`, as if built without `_MT`,
  yet 25 functions (including that map's `erase`, 0x589a50) do lock.
* **Odd loops.** `while (!pcName) pcName = " ";` compiles to a test of the
  literal's address against NULL, a loop the original really contains.

## Names

* Classes and functions with a known name (from NetImmerse RTTI strings, debug text, or community research) use that name.
* Otherwise use a descriptive working name, or `FUN_00xxxxxx` / `DAT_00xxxxxx` until one is known. Renaming later just means updating the decorated name in `units.json`.

## Function boundaries

`build/function_index.json` comes from a heuristic scan (`tools/scan_functions.py`). If you find a wrong boundary, fix it in a pull request, or regenerate the index from a Ghidra export with `--from-list`.
