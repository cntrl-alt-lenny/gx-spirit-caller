# Source style

For code you add or are already editing; nothing else is reformatted. Every match stays: names,
comments and spacing do not change the bytes, but types, declarations, statement order and macros
can, so run `tools/fastmatch.py` after each step. A worked example is overlay 20:
[`src/overlay020/ov020_quiz.c`](../src/overlay020/ov020_quiz.c), with the evidence for each name in
[`docs/batches/readability-pilot-ov020.md`](batches/readability-pilot-ov020.md).

1. **Names.** Functions: `OvNNN_VerbObject` in an overlay, `Subject_VerbObject` in main, the SDK's
   own name for SDK code, confirmed by a source and not from memory ([the
   prefixes](code-tour.md#what-the-library-prefixes-mean)). Data: `gOvNNN_Noun` in an
   overlay, `gNoun` in main. Parameters, locals and members: `camelCase`. Types: `PascalCase`. Say
   what it does, not how it looks. Use one word for one thing, and pairs for pairs (Draw and Clear,
   Show and Hide).
2. **Evidence.** A name needs code, a string, a data file or the SDK behind it, and the callers must
   agree. Look at the files the code loads. Record old name, new name and evidence in the batch
   file. Older names and comments can be wrong: check them too, and correct them or say so.
3. **Not sure.** A wrong name is worse than a placeholder. Keep `func_…` or `data_…`. When only the
   subject is known, subject plus address is allowed (`Text_<address>`) and counts as partial, not as
   named. Unknown members are `unk` plus hex offset, unread space is `pad` plus offset. For a
   placeholder you call, write what you know beside its declaration.
4. **Renaming.** Use `python tools/rename_symbol.py --cascade --version <region>`, one region at a time: a
   placeholder is an address, and the same address is another function in another region. The
   tool also spells the lines of the two baselines with the new name. If it warns that a fake-match
   line quotes the old name, leave the symbol alone or correct that source: such a line counts as growth.
   If a symbol has a second name at the same address (`X` and `X_alias`), rename only one of the two in a
   pull request.
   After a EUR rename, carry it over. Each region must have been built once. Run
   `python tools/region_sync.py --version usa` to see what would change, then again with `--write`; then
   do the same for `jpn`. It lists names it refused, but not names it found no counterpart for, so look
   for the new name in the `symbols.txt` of both regions.
5. **Types and headers.** What two files use goes to `include/game/`; what one file uses stays in it.
   One object, one type, with its size and the offsets that help. If a file only matches with its own
   view of a type, keep it and say why.
   Many library functions are declared in `libs/*/include` (`<nitro/mi.h>`, `<nnsys/g2d.h>`,
   `<runtime/string.h>`): include the header instead of an `extern` line. If the file then no longer
   matches, keep the line and add it to `docs/ledger/library-declarations-kept.tsv`.
6. **Constants.** Characters as characters, counts and pixels in decimal, masks and addresses in hex,
   `sizeof` for sizes (it is unsigned, which can change a comparison). `enum` for a set of values,
   `#define` for one, `UPPER_SNAKE` for both. `REG_…` for registers, `REG_DB_…` for those of the sub
   engine. Name a number only when its meaning is known. Do not give a small member an enum type:
   enums are 4 bytes here.
7. **Layout.** `.editorconfig`, 100 columns, `{` on the same line and always there, `Type *p`,
   `if (`, a blank line after the declarations and between functions.
8. **Comments.** One or two lines above a function when the name does not say it all: units, odd
   cases, what is returned. A file with a whole subject starts with how it works. Code that exists
   only to match gets one line with the reason ([recipes](matching-recipes.md)); try the plain form
   first, it often matches too. No assembly listings, no notes on how or when the work was done,
   nothing "unverified" on matched code.
9. **Files.** One function: the file has its name. A whole subject: `ovNNN_subject.c`. Split or join
   only on evidence of the original file, as a change of its own. Keep `.legacy`, `.legacy_sp3`,
   `.sp1p2` and `.thumb`: they choose the compiler. In `.cpp`, class and parameter types are part of
   the symbol; the rename tool refuses those names.

Done means: a newcomer can say what each function does without a list of addresses, every new name
has its evidence, all three ROMs rebuild, and no baseline grew.
