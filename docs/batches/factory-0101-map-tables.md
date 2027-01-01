# Batch factory-0101-map-tables

1 January 2027. Written by GPT 6.3 Astra and Claude Opus 5.6, integrated by Claude Opus 5.6 as Brain. The pull
request names the reviewers and gives the result of the full three-version gate.

Initialised data in C goes from 99.6% to 99.9% in all three versions. None of it is in assembly any more.

- **The map of the island is whole.** `gOv011_Areas` is one table of five records, no longer a head, three
  parts and a tail. The compiler sorts the constants of a file by size, and the tables from
  `gOv011_AreaRoutes` on are 125, 144 and 570 bytes long with nothing between
  them but one byte of padding: one file.
- **`gOv011_PlacePictures` starts eight bytes later than its label said.** What looked like an unused first row
  is the last of four pairs of words that nothing refers to.
- **The sound decoder's tables are C:** `libs/dtcm/adpcm_tables.c` replaces the last listing with initialised
  data. Working memory in listings stays.
- **References corrected,** in each version: seven loads in overlay 11 whose base lies before its table because
  the code counts from 1, and a setting of the processor that only looked like a pointer. Each has its evidence
  in `tools/relocs_exceptions.txt`.
- **One new line in each `proven_objects.txt`,** for `gOv011_Areas`, checked by a verifier who did not write it.

## Left out, 200 bytes in each version

- `gFsDigestHmacKey`, 64 bytes of a key.
- 21 words that no code is known to read, and 52 bytes of padding before `.bss`.
