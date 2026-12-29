# Batch factory-1229-headers

29 December 2026. GPT 6.3 Astra wrote it, Claude Opus 5.6 integrated it as Brain. GPT 6.2 Sol
reviewed the parts as they came and what Brain did by hand, Claude Opus 5.6 Astra's work at
the end. The owner gave Brain leave in advance to merge a batch once an independent review
accepts it, the three-version gate passes and all GitHub checks are green.

## Done

- **Prototypes stand in headers.** About 14,600 function declarations that files repeated at
  their heads moved into headers by subject (`include/game/*.h`); the definition and all
  callers see the same one. A declaration that a file needs with another type for its bytes stays local.
- **One saved game.** The 6,924 bytes of the save have one record (`include/game/save.h`) in
  place of 22 private ones.
- **Card names instead of numbers** in about 1,650 comparisons and tables, from the game's own
  English texts (`include/game/card_ids.h`). Numbers without a text, and values that are
  not proven to be cards, stay.
- **Readable functions:** names of variables, parameters and members that say what they hold,
  and loops and early returns in place of most `goto`.
- **Comments:** notes of old work steps are out of about 1,700 files.
- **Objects that the original code shows to be one:** 19 lines for each version in
  `proven_objects.txt`. Where a line covers bytes that no function reads, its text says so.
- **The port tool** `tools/region_sync.py` brings more files to USA and JPN. With
  `--pending-objects` it takes lines for objects whose old files the same run replaces.

Bytes that stand in C and C++ files, by the files that `config/<region>/**/delinks.txt` names,
before (`bd50996051`) and after:

| | Before | After |
|---|---:|---:|
| EUR data with contents | 476,416 of 543,712 (87.6%) | 477,448 (87.8%) |
| USA and JPN data with contents, each | 414,848 of 543,736 (76.3%) | 453,640 (83.4%) |
| EUR `.bss` | 3,424,512 of 4,067,552 (84.2%) | 3,458,224 (85.0%) |
| USA and JPN `.bss`, each | 3,421,744 of 4,067,552 (84.1%) | 3,456,776 (85.0%) |
| USA and JPN named data symbols, each | 8,810 of 10,386 | 9,217 of 10,386 |

## Checked

The full three-version gate and the reviews are quoted in the pull request.

## Follow-ups

| Item | Detail |
|---|---|
| Names of functions and data, types of data | The names of the game's functions (not the console's libraries) and of data in C were read against the code after this batch; the corrections come next |
| Local declarations | About 4,000 declarations of functions stay at the heads of files: assembly, libraries, or a type that differs for the bytes |
| Data that did not reach USA and JPN | 113 files, 26 KB per region; the tool lists each with its reason (`--report`) |
| Code whose original differs in USA and JPN | 115 files, 61 KB: they keep their own files |
