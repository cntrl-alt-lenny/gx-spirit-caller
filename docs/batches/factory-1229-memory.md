# Batch factory-1229-memory

29 December 2026. GPT 6.3 Astra wrote it, Claude Opus 5.6 integrated it as Brain. GPT 6.2 Sol
reviewed the parts as they came and what Brain did by hand, Claude Opus 5.6 Astra's work at
the end. The owner gave Brain leave in advance to merge a batch once an independent review
accepts it, the three-version gate passes and all GitHub checks are green.

## Done

Bytes that stand in C and C++ files, by the files that `config/<region>/**/delinks.txt` names, before
(`fcb0f2f74a`) and after. Data with contents is `.data`, `.rodata` and the like.

| | Before | After |
|---|---:|---:|
| EUR data with contents | 408,320 of 543,712 (75.1%) | 476,416 (87.6%) |
| USA data with contents | 192,522 of 543,736 (35.4%) | 414,848 (76.3%) |
| JPN data with contents | 192,522 of 543,736 (35.4%) | 414,848 (76.3%) |
| EUR `.bss` | 692,680 of 4,067,552 (17.0%) | 3,424,512 (84.2%) |
| USA `.bss` | 690,876 of 4,067,552 (17.0%) | 3,421,744 (84.1%) |
| JPN `.bss` | 690,876 of 4,067,552 (17.0%) | 3,421,744 (84.1%) |
| EUR named data symbols | 8,279 of 10,380 | 9,295 of 10,380 |
| USA named data symbols | 6,248 of 10,386 | 8,810 of 10,386 |
| JPN named data symbols | 6,248 of 10,386 | 8,810 of 10,386 |

- **Working memory as C:** the big buffers and records of the main program and 16 overlays have
  a type and a size that follow from the functions that use them.
- **Tables as C:** the duelists' schedules, the small monsters, and most of what was left.
- **Prototypes:** about 160 declarations that differed from their function now agree with it.
- **Names** for about 1,000 more variables and tables. The memory functions that were called
  `Task_...` have names that say what they do (`Memory_AllocForGroup`, `Memory_FreeBlock`, ...).
- **Numbers that were taken for pointers:** words of tables that happen to equal an address
  (visual IDs, location codes, sines, texture coordinates) had relocations in `config/<region>/**/relocs.txt`.
  They are out, each with its proof in `tools/relocs_exceptions.txt`, and 30 lines of
  `tools/reference_baseline.txt` that excused them are gone too.
- **The port tool** `tools/region_sync.py` finds the place of data in USA and JPN in more ways,
  each checked against the bytes and references of that region.

## Checked

The full three-version gate and the reviews are quoted in the pull request.

## Follow-ups

| Item | Detail |
|---|---|
| File names packed by the compiler in EUR | 61,988 bytes rebuild exactly as C, but the names are reached through tables only: no function loads an address in these blocks, which `tools/proven_objects.py` asks for. A decision about that rule is the owner's |
| `.bss` in assembly | 632 KB in EUR, 524,288 of them one sound buffer |
| Data that did not reach USA and JPN | The tool lists each file with its reason (`--report`) |
| Bugs of the original game | Not part of this batch |
