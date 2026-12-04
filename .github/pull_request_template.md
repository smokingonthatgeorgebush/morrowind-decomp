<!-- See CLAUDE.md and CONTRIBUTING.md before submitting. One subsystem per PR. -->

## What matches

<!-- Paste the OK output of
     python3 tools/build_and_match.py --only src/game/your.cpp

     Every address newly registered in build/units.json MUST have its OK
     line here. .github/pr_guard.py warns if one is missing. -->

```
  OK   0x00ADDRESS ?Name@Class@@...  (NN bytes)
```

## Verification

<!-- If check_image.py or build_and_match.py cannot run (no Morrowind.exe,
     no VC6, no Wine): do NOT edit build/units.json. Keep the code as
     // NOT MATCHING YET (UNVERIFIED): <why>, open this PR as a draft, and
     add the "unverified" label. -->

- Verification run on: `Morrowind.exe 1.6.1820` with Visual C++ 6.0:

## Checklist

- [ ] `python3 tools/validate_recipe.py` passes (no game files, recipe well formed, no unapproved naked asm)
- [ ] `python3 tools/build_and_match.py -j 8` reports zero mismatches
- [ ] `python3 -m unittest discover -s tests` passes (needs clang)
- [ ] Every address newly added to `build/units.json` has its `OK` line pasted above
- [ ] No generated C was added without maintainer approval, a committed generator with `--write`/`--check`, a CI check, and a GENERATED source header
- [ ] New hand-written functions use reference names where available (no avoidable `FUN_xxxxxxxx`)
- [ ] I did not commit game files, assets, or code copied from the binary
- [ ] I own a legitimate copy of Morrowind GOTY 1.6.1820

## Claims

<!-- Link the claim issue(s) this closes: Closes #NN -->
