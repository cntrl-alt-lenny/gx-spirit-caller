# Batch factory-1231-finish

31 December 2026. Claude Opus 5.6 wrote it and integrated it as Brain. GPT 6.3 Astra, Gemini Neon and
Gemini Helium reviewed the parts. The owner allowed four labelled exceptions and one narrow rule for file
names, and gave Brain leave in advance to merge a batch once an independent review accepts it, the
three-version gate passes and all GitHub checks are green.

## Done

- **The last library functions that came from C are C.** Assembly stays where the original was written in it
  (`region-leftovers.md`) and for the BIOS calls. The three kinds of exception that the source needed say so in
  their files: `volatile` locals in three functions, two stack sizes as constants of the linker, and one inline
  `clz` helper. `tools/check_fake_matches.py` and `tools/check_references.py` list each place. For the fourth,
  start-up functions of C++ files, `check_references.py` accepts the compiler's own names by their form.
- **Packed file names are C.** Tables point into three blocks of names; `config/<region>/file_name_blocks.txt`
  lists them and `tools/file_name_blocks.py` has the rule.
- **Working memory is C in EUR:** 550 KB more, 524,288 bytes of it one sound buffer.
- **A new gate check,** `tools/check_link_layout.py`: the linker must put each symbol where `symbols.txt` has
  it. Two build steps correct addresses after the link, so the SHA-1 could not show that.
- **Thirteen relocations were no pointers** (message numbers, a request, a memory border).
  `tools/relocs_exceptions.txt` has the evidence.
- **Natural control flow** in 55 files that had a `goto`, plain members in place of sums of addresses, and more
  members and data with names that their readers prove.
- **USA and JPN follow.** The files they keep for themselves read like the European ones and use their own
  headers.
- **A difference between the versions** that was not known: four duel bonuses pay other amounts
  (`region-differences.md`).
- **Faults of the original game:** 266 more cases in `docs/original-bugs.md` and `docs/original-card-bugs.md`.
- **Dead files are gone:** ten sources that no build used, and headers that no file included.

| | Before (`0ded9065aa`) | After |
|---|---:|---:|
| EUR data with contents in C | 87.8% | 99.2% |
| USA and JPN data with contents in C, each | 86.8% | 98.7% |
| EUR working memory (`.bss`) in C | 85.0% | 98.6% |
| `goto` in EUR | 260 in 109 files | 199 in 54 files |
| Differences in `tools/reference_baseline.txt` | 16 | 6 |

## Checked

The pull request sums up the reviews and gives the result of the full three-version gate.

## Follow-ups

| Item | Detail |
|---|---|
| Working memory in assembly | 45 KB in EUR, where the code reaches several variables from one address; 607 KB each in USA and JPN, which can follow Europe |
| Names without proof | 33 placeholder names that EUR code uses, 365 uses of `unk` members |
| Files that USA and JPN keep for themselves | The original code differs, or no European twin was found |
