# Batch factory-1228-names-types

28 December 2026. Claude Opus 5.6 and Sonnet 5.6 wrote the changes, GPT 6.3 Astra
repaired the mixed-up numbers and pointers. Astra and Gemini Neon reviewed, neither
its own work, and Brain integrated. For this round the owner
gave Brain leave in advance to merge a batch once an independent review accepts it,
the three-version gate passes and all GitHub checks are green.

## Done

| With a real name | Before | After |
|---|---:|---:|
| EUR functions | 9,254 of 11,019 | 10,823 of 11,019 |
| USA functions | 9,247 of 11,018 | 10,821 of 11,018 |
| JPN functions | 9,247 of 11,018 | 10,821 of 11,018 |

- **Names:** functions and data of the main program and the overlays; EUR data
  symbols (with BSS) without an address in the name 2,212 -> 4,636 of
  12,034. A name was taken only when its author was sure and a reader of another model agreed,
  or when that reader gave a better one.
- **The main program (`src/main`):** story, scripts, system work, 3D objects,
  sound, wireless, sockets and the online library use structures and named
  fields instead of offsets.
- **The duel (overlay 2):** most effect functions take the real effect record, and
  well over a thousand files are readable; some 70 more in the other overlays.
- **Library functions that all three versions share:** 14 names, given in all
  versions at once.
- **One declaration for each function:** prototypes take over the types of the
  definition. 6,460 EUR prototypes differed from it before, 2,104 do now. Two of
  those agreed before: `Sound_SetPitch` (the bytes need it) and
  `Dwc_SetClosedCallback` (one type written in two ways).
- **Numbers and pointers:** calls that pass one where the other is declared were
  looked for with a second compiler. None is left that `main` did not have.
- **USA and JPN** follow EUR, now also in about 75 functions of the online part whose
  code differs from EUR's only in offsets that are 8 bytes smaller. For each of
  them a comparison of the built objects showed the same instructions, the same
  references by name and the same order.
  `proven_objects.txt` and the baselines changed only where they quote a name or a path.
- **Bugs of the original game:** cases 147 to 161 of
  [`original-bugs.md`](../original-bugs.md).
- **Tool fault corrected:** `check_call_mismatches.py` read a label such as
  `case A | B:` as part of the call after it. Its list is five lines shorter.
  `port_to_region.py` finds a data object by its real name too.
  `objdiff_resolve_relocs.py` now takes the address of a named symbol from `symbols.txt`; before, a
  name plus an offset and the original's own label counted as different.

Natural C: 99.18% in EUR as before, 99.10% -> 99.16% in USA and JPN.

## Checked

The full three-version gate and the reviews are quoted in the pull request.

## Follow-ups

| Item | Detail |
|---|---|
| Online files of USA and JPN | EUR's match record is 8 bytes longer at 0x174, so the port tool leaves out the functions that use it, also the 75 above. Their files need care by hand when EUR changes. Both regions now have their own `dwc_match.h`, `dwc_session.h` and `wifi_session.h` |
| Declarations that still differ from the definition | 2,104 EUR prototypes in 1,031 files. Most need a shared structure in place of a private one |
| Port tool | A version that also ports functions with a moved field was tried and twice rejected in review; it is not part of this batch |
| Misleading older names | `Task_PostLocked`, `Task_InvokeLocked` and their family allocate and free memory |
| Two callback types | `DwcAuth` allocator and free callbacks take an integer first in `dwc_session.h` and a pointer in `dwc_http.h` |
| Names that need care | `func_020aaddc` (its proposed name clashes with a file name) and `data_027e0000` (also used by tests) |
