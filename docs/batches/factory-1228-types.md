# Batch factory-1228-types

28 December 2026. Claude Opus 5.6 and Sonnet 5.6 began it, GPT 6.3 Astra did most of the
work. Gemini Neon and GPT 6.2 Sol reviewed, neither its own work, and Brain integrated.
For this round the owner gave Brain leave in advance to merge a batch once an independent
review accepts it, the three-version gate passes and all GitHub checks are green.

## Done

| | Before | After |
|---|---:|---:|
| EUR prototypes that differ from their function | 2,104 | 267 |
| EUR functions with a real name | 10,823 of 11,019 | 10,947 of 11,019 |
| USA and JPN functions with a real name | 10,821 of 11,018 | 10,939 of 11,018 |
| EUR data symbols without an address in the name | 4,636 of 12,034 | 4,811 of 12,034 |

- **One declaration for each function:** the shared records of `include/game` take the place
  of private ones, and lost member names came back. Of the 267 rows left, 94 are declarations of
  `Ov002_StartScreenCommand`, which spell its one record of three words as single words.
  About 70 come from the counting script, which reads `asm` as part of a type. That script
  compares each prototype with its definition and is Brain's own, not in this repository.
- **Two sets of records with one name** are gone: the wireless settings and the scan result,
  the load request for graphics, sockets and poll records exist once.
- **USA and JPN** follow EUR. 78 files kept by hand in each took EUR's shape where the code
  allows it.
- **Proven objects:** nine lines each for USA and JPN (`config/<region>/proven_objects.txt`), for
  objects EUR already lists. GPT 6.2 Sol looked each of them up in that version's original
  code. It found the text of the letter table wrong by four bytes, corrected in all three.
- **Ledger:** `docs/ledger/call-mismatches.tsv` is 14 rows shorter: solved call faults and three false alarms
  of the script; one row only changed a name.

## Checked

The full three-version gate and the reviews are quoted in the pull request.

## Follow-ups

| Item | Detail |
|---|---|
| Declarations that still differ | 267 rows, see above. About 20 stay because the byte check cannot see their file |
| Two tables without a proof line in USA and JPN | `gOv008_Shop` and `gOv002_CardListHandlers`: proven, but the tool refuses a range that ends outside the file that defines it |
| Files kept by hand that need new headers | `region_sync.py` refuses one that does not compile with the old headers. A looser check was tried here and taken out again: reviews kept finding wrong objects it let through |
| Bugs of the original game | Found during this batch, not part of it |
| Misleading older names | `Task_PostLocked`, `Task_InvokeLocked` and their family allocate and free memory |
