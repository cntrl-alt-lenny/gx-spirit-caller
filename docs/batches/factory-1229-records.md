# Batch factory-1229-records

29 December 2026. GPT 6.3 Astra wrote it, Claude Opus 5.6 integrated it as Brain. GPT 6.2 Sol
reviewed the parts as they came and what Brain did by hand, Claude Opus 5.6 Astra's work at
the end. The owner gave Brain leave in advance to merge a batch once an independent review
accepts it, the three-version gate passes and all GitHub checks are green.

## Done

- **More records are shared.** Function files of the European version had 604 record descriptions of their
  own; 125 are left, for local layouts and where the compiler gives other bytes with the shared one.
- **Local declarations of data** fell from 4,310 to 1,501, as many moved into headers by subject
  (`include/game/*.h`). Some views that matching needs still differ from the definition.
- **Names of members** that offsets or `unk` stood for, where all readers and writers prove what they hold.
- **322 names of functions and data corrected.** GPT 6.3 Astra read the files of the game's functions and of
  the data in C against their names; only what GPT 6.2 Sol accepted is applied. The final review
  changed nine names, two of them from that list.
- **Comments and types of data** corrected from the same reading.
- **USA and JPN follow**, also with names the port had not taken over.
- **The port tool** `tools/region_sync.py` checks the prototypes it recognises against the named definitions that
  stay in the region, drops a comment with its declaration, and leaves out comments worded for one version.

Bytes of data that stand in C and C++ files, by the files that `config/<region>/**/delinks.txt`
names, before (`0fa037be80`) and after:

| | Before | After |
|---|---:|---:|
| EUR data with contents | 477,448 of 543,712 (87.8%) | the same |
| USA and JPN data with contents, each | 453,640 of 543,736 (83.4%) | 471,824 (86.8%) |
| EUR `.bss` | 3,458,224 of 4,067,552 (85.0%) | the same |
| USA and JPN `.bss`, each | 3,456,776 of 4,067,552 (85.0%) | 3,458,504 (85.0%) |

## Checked

The pull request sums up the reviews and gives the result of the full three-version gate.

## Follow-ups

| Item | Detail |
|---|---|
| Members and symbols without proof | 485 uses of members named by offset in 174 European files; `SpriteScript_020xxxxx` types in 76; placeholder names of functions and data in 133 |
| Control flow | 260 `goto` in 109 files, some of them good C |
| Files that USA and JPN keep for themselves | The original code differs, no European twin was found, or another check stopped the port; many still have older wording and records of their own |
| Data that did not reach USA and JPN | 19 files per region; `python tools/region_sync.py --version usa --report <file>` lists each file with its reason |
| `data_020b46a0` and its neighbour | Two adjacent files, 64 bytes; check their readers before joining them |
