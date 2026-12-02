<!-- See CLAUDE.md and CONTRIBUTING.md before submitting. One subsystem per PR. -->

## What matches

<!-- Addresses, decorated names, and the OK output of
     python3 tools/build_and_match.py --only src/game/your.cpp -->

```
  OK   0x00ADDRESS ?Name@Class@@...  (NN bytes)
```

## Checklist

- [ ] `python3 tools/validate_recipe.py` passes (no game files, recipe well formed)
- [ ] `python3 tools/build_and_match.py -j 8` reports zero mismatches
- [ ] `python3 -m unittest discover -s tests` passes (needs clang)
- [ ] Every function in this PR is reported `OK` by `build_and_match.py`
- [ ] I did not commit game files, assets, or code copied from the binary
- [ ] I own a legitimate copy of Morrowind GOTY 1.6.1820

## Claims

<!-- Link the claim issue(s) this closes: Closes #NN -->
