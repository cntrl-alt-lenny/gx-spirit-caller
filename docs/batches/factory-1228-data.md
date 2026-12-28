# Batch factory-1228-data

28 December 2026. GPT 6.3 Astra wrote it, Claude Opus 5.6 integrated it as Brain. GPT 6.2
Sol reviewed the parts as they came, Claude Opus 5.6 Astra's work at the end, and Sol the port
tool and what Brain did by hand. The owner gave Brain leave in advance to merge a batch once an
independent review accepts it, the three-version gate passes and all GitHub checks are green.

## Done

Data with contents (`.data`, `.rodata` and the like, without `.bss`), by the files that
`config/<region>/**/delinks.txt` names, before (`f63cb1dc06`) and after:

| | Before | After |
|---|---:|---:|
| EUR, in C and C++ files | 162,444 of 543,712 bytes (29.9%) | 408,320 (75.1%) |
| USA, in C and C++ files | 11,622 of 543,736 bytes (2.1%) | 192,522 (35.4%) |
| JPN, in C and C++ files | 11,622 of 543,736 bytes (2.1%) | 192,522 (35.4%) |
| EUR named data | 3,690 of 10,380 symbols | 8,279 of 10,380 |
| USA named data | 3,476 of 10,382 symbols | 6,248 of 10,386 |
| JPN named data | 3,476 of 10,382 symbols | 6,248 of 10,386 |

The `data` line of `tools/progress.py` is another measure: every byte in a file marked
complete, with assembly files and `.bss`. It rose from 93.07% to 98.39% (EUR), 89.26% to
93.17% (USA) and 89.24% to 93.15% (JPN).

The code's share in C has not changed (99.18% natural C in EUR).

- **Data as C:** many tables, texts, file names and scripts of the main program and the
  overlays are C with types now. Names of files and scripts follow their own text
  (`gPath_...`, `gFile_...`, `gOv000_ScriptName_...`).
- **Shared declarations** in headers of `include/game` for much of the data of the main
  program and overlay 0, with the type of the definition.
- **Readable code:** parameters, locals and members in the duel, the main program, its
  libraries and the small overlays have names where the code shows what they are.
  A placeholder stays where it does not.
- **Script commands** have one vocabulary, `include/game/script_commands.h`.
- **The port tool** `tools/region_sync.py` carries files over that hold data only. A datum's
  place must be named by a reference of a proven function or table, or follow from the order
  between two such data; its bytes and references are then compared like those of code.
- **The fake-match lint** also finds sections chosen through `#pragma define_section`,
  directly or behind simple macros. A draft of this batch did that in 14
  files. Eleven of the ranges are plain C now; three are partly raw again.
- **Names corrected** in all three versions: the eleven root keys of the http client and their table
  were called certificates, one flag of the warp screen and one path had a wrong word.

## Checked

The full three-version gate and the reviews are quoted in the pull request.

## Follow-ups

| Item | Detail |
|---|---|
| Three packed ranges of file names in EUR | 0x020d6a60-0x020e0980, 0x020e65b0-0x020f7a00 and 0x020fa450-0x020fb0c0: the compiler orders the tables by size, so plain C does not give their order |
| Data files that did not reach USA and JPN | The same in both. By size mostly files that do not define every name which the region's symbol file has in their range (93 files, 679 KB with `.bss`); by number mostly small data that no proven reference places (852 files, 56 KB). The tool lists each with its reason (`--report`) |
| Unnamed data | About a fifth of the EUR data symbols, two fifths in USA and JPN |
| Declarations that differ | Some data still have local declarations of another type (`data_0210594c`, `data_02105a4c`). Prototypes that differ from their function: about 270 by a rough count, not verified |
| Misleading older names | The function `is_async` of the file system tells whether a request is synchronous; `Task_PostLocked`, `Task_InvokeLocked` and their family allocate and free memory |
| Bugs of the original game | Not part of this batch |
