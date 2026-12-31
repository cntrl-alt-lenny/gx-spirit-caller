# Batch factory-1231-layout

31 December 2026. Written and integrated by Claude Opus 5.6 as Brain. The pull request names the reviewers
and gives the result of the full three-version gate.

- **Braces** round the one-line bodies of `if`, `else`, `for` and `while` in EUR, USA and JPN, as
  `docs/source-style.md` asks. A script added them and wrapped some long conditions after an operator. It left
  statements inside macros alone, and some conditions are still over 100 columns.
- **Layout of the uneven files:** files that were packed, indented by one space or still without a brace were
  laid out by clang-format, with some macros in them. A few comments were reworded, moved or, where their
  subject was gone, removed.
- **`G3d_InstallCommandBuffer` takes a `GeometryBuffer *`,** which its caller has, and is declared once.
- **USA and JPN declare `DwcMatch_HandleNatResult` in `dwc_nat.h`,** as EUR does.

Of the 1,934 changed source files and headers, 19 differ in more than layout, braces and comments: 15 for the
buffer and four for the moved declaration. No tool, baseline or evidence file changes.

## Follow-ups

- `get48bits_2` returns 32 bits though its caller takes 64. The natural 64-bit forms that were tried add
  instructions.
- `region_sync.py --module`: if the run renames a symbol, a regional C file outside the chosen modules that gets
  the old name from a shared header, or a listing that all versions share, can be left with the old name.
