# Compiler quirks

What the toolchain does that a first attempt at matching a function in this game
will not expect. Each entry says what you see, why, what to do, which compiler
tier it concerns, and where the full write-up is. Paths in `docs/research/` are
at the git tag `archive/pre-redesign-2026-09-23`; read one with
`git show archive/pre-redesign-2026-09-23:<path>`. Paths in `src/` and `tools/`
are in this tree.

The five tiers are chosen by file name ([`BUILD.md`](../BUILD.md)): `.c` is
mwcc 2.0/sp1p5, `.sp1p2.c` is 2.0/sp1p2, `.legacy.c` is 1.2/sp2p3,
`.legacy_sp3.c` is 1.2/sp4 and `.thumb.c` is 1.2/base. All share the same flags.
The suffix `.legacy_sp3` is historical: that tier used 1.2/sp3 until December
2026, and its files were not renamed.

## Picking the tier

### Two-step epilogue: `pop {regs, lr}; bx lr`

- **See:** the body matches but the return is `pop {..., pc}` where the target
  has `pop {..., lr}` then `bx lr`.
- **Cause:** only mwcc 1.2/sp2p3 and earlier emit the two-step return. No flag
  or pragma makes 2.0 do it (`-O0` does, but also spills arguments).
- **Do:** rename the file to `.legacy.c`.
- **Tier:** 1.2/sp2p3.
- **Source:** `docs/research/style-a-epilogue.md`.

### `push` without r3 plus `sub sp, #4`, returning `pop {..., pc}`

- **See:** 2.0 pushes an extra `r3` to keep the stack 8-aligned, while the
  target pushes the real registers and does `sub sp, sp, #4`.
- **Cause:** that prologue with a one-step return is 1.2/sp3 and 1.2/sp4 only.
- **Do:** rename to `.legacy_sp3.c`. Classify by the epilogue first:
  `sub sp, #4` appears in both 1.2 tiers and is sometimes absent from
  either, so only the pop shape tells sp2p3 from the later two.
- **Tier:** 1.2/sp4.
- **Source:** `docs/research/sp3-routing-decision.md` and the pitfall notes in
  `docs/research/style-a-epilogue.md`.

### Loads in another order on 1.2/sp3

- **See:** an old draft or ledger row for `.legacy_sp3.c` that has the right
  length but loads and stores a few values in another order or in other
  registers. In `DwcAp_InitConnection` the target reads one configuration byte at a
  time and sp3 reads two before it stores the first.
- **Cause:** the patch level. The tier used 1.2/sp3 until December 2026. 1.2/sp4
  gave the same object, relocations included, for all 1,469 `.legacy_sp3.c`
  files that the three regions had then, and it also matches `NNSi_G3dFuncSbc_NODEMIX`,
  `Dwc_InitSession` and `DwcAp_InitConnection`, which are not exact on sp3.
- **Do:** compile a draft that was stuck on sp3 again before you change it.
- **Tier:** 1.2/sp4.
- **Source:** `LEGACY_SP3_MWCC_VERSION` in `tools/configure.py`.

### Thumb switch: `add r0, pc; bx r0`

- **See:** a Thumb function with a jump table is right except at the jump. The
  target has `add r0, pc` and `bx r0`; 1.2/sp2p3 has `add pc, r0`, and the
  offsets around it move by two bytes.
- **Cause:** the patch level. Of the 25 installed compilers only 1.2/base,
  1.2/sp2 and 1.2/b56 emit the `bx` form. 1.2/sp2 matches none of the six
  functions that have it. 1.2/b56 matches all six but not `Ov004_HandleAossAnswer1`
  and `Ov004_HandleAossPacket`. Only 1.2/base matches everything. The tier used 1.2/sp2p3 until December 2026;
  1.2/base gave the same object, relocations included, for all 131 `.thumb.c`
  files that the three regions had then.
- **Do:** nothing, `.thumb.c` compiles with 1.2/base. The `.legacy.c` tier stays
  on 1.2/sp2p3: three of its files declare `__memcpy` with a `const` source,
  which 1.2/base refuses.
- **Tier:** 1.2/base.
- **Source:** `src/overlay004/Ov004_ReadAossStation.thumb.c`, and
  `THUMB_MWCC_VERSION` in `tools/configure.py`.

### Leaf function with a completely different shape

- **See:** no prologue at all, yet the 2.0 compile diverges from the first few
  instructions, with a different instruction count.
- **Cause:** 2.0 has peepholes the 1.2 tiers lack. It turns a 16-bit mask
  `and` into an `lsl`/`lsr` pair, folds several MMIO base addresses into one,
  rewrites `ands; bne` as `tst; bne` and uses `mvn` where flat thunks had
  `sub`.
- **Do:** try the same body as `.legacy.c` before reshaping the C.
- **Tier:** 2.0 (the fix is 1.2/sp2p3).
- **Source:** `docs/research/codegen-walls.md` C-71, C-15 and C-23.

### One word too long on 2.0/sp1p5

- **See:** a one-step (`pop {..., pc}`) function that is right except for one to
  eight extra words. Where the target stores several registers with one `stm`,
  ours stores the last register on its own: `Text_DrawOwnGlyph` has
  `stm sp, {r0, r2, lr}`, and sp1p5 gives `stm sp, {r0, r2}` and
  `str lr, [sp, #8]`. Functions with 64-bit arithmetic come out seven or eight
  words too long.
- **Cause:** the patch level. 2.0/sp1p5 is probably slightly newer than the
  compiler the game was built with. When this tier was added, 2.0/sp1p2 gave
  the same code as sp1p5 for every one of the 10,248 EUR files on the default
  tier except one. It also turned ten stuck functions (7,024 bytes) into exact
  matches, and none of the 157 unsolved functions with a draft scored worse.
  By now 14 functions match only there.
- **Do:** compile the same C as `.sp1p2.c`. Do this before reshaping any draft
  that is stuck on the default tier; `cmatch_loop.py` does it by itself. Use
  the suffix only when the same source does not match on the default tier.
- **Exception:** `Ov002_ApplySkullInvitation` matches on sp1p5 only. The target has
  `mul r1, r8, r1` at +0x118 where sp1p2 gives `smulbb r1, r8, r1`, and no
  spelling tried so far changes that. It is why the default is still sp1p5.
- **Tier:** 2.0/sp1p2. 2.0/sp1 gave the same code in every case compared (the
  same 10,248 files, the ten functions and the drafts), so nothing yet tells
  the two apart; sp1p2 was taken as the one nearer the default.
- **Source:** the `.sp1p2.c` files, for example
  `src/main/Text_DrawOwnGlyph.sp1p2.c` and
  `src/overlay002/Ov002_OpenDialog.sp1p2.c`.

## Reading objdiff

### objdiff under 100% on a unit that links byte-identical

- **See:** `ninja sha1` passes but a `.sp1p2.c`, `.legacy.c`, `.legacy_sp3.c`
  or `.s` unit is not counted as matched.
- **Cause:** objdiff compares unlinked objects, and our objects carry more or
  different relocation records than `dsd delink`'s. `objdiff_resolve_relocs.py`
  applies relocations to a fixed base before the comparison, which fixed most
  of these. A hand-written `.s` with raw `.word` literals can still differ.
- **Do:** trust the three-ROM SHA-1 for the bytes and
  `tools/check_references.py` for the relocations. Look at the resolved diff
  only for a real byte difference.
- **Tier:** all.
- **Source:** `docs/research/objdiff-fuzzy-vs-complete-metric.md`.

### `ninja report` fails for units you did not touch

- **See:** objdiff-cli panics in its ARM code, or reports a missing target
  object.
- **Cause:** an upstream objdiff bug on `.text` with no function symbol, and
  routed units whose object was never built.
- **Do:** nothing. `objdiff_filter_panic_units.py` drops those units before the
  report. Do not "fix" them in source.
- **Tier:** none (tooling).
- **Source:** `docs/research/objdiff-arm-crash-workaround.md`.

## Layout and linking

### Two-byte shifts after a Thumb unit

- **See:** everything after a small Thumb unit is shifted by 2 bytes.
- **Cause:** mwcc emits Thumb `.text` 4-aligned, dsd's linker script has
  `ALIGNALL(4)` and mwasmarm pads `.text` to a multiple of 4.
  `patch_section_align.py` and `patch_lcf_arm9_align.py` undo all three in the
  build.
- **Do:** check that those build steps ran (a full `ninja`). Ship SWI and
  other tiny Thumb thunks as one `.s` each, like `src/main/Div.s`: dsd
  rejects a unit with several separate `.text` ranges.
- **Tier:** all.
- **Source:** `docs/research/thumb-align-wall.md`.

### 8- or 12-byte shims, and ov004's data moving by 0x400

- **See:** a `func_<addr>` that is only `ldr; bx` plus a word; or ov004
  `.rodata`, `.data` and `.bss` shifted by about 1 KB.
- **Cause:** mwldarm makes interwork veneers. ov004's come from its data
  symbols sharing addresses with ov002 functions (ov004 starts inside the
  address range of ov002). `patch_ov004_veneers.py` and `ALIGNALL(2)` on ov004 undo them in the
  build.
- **Do:** ship a shim as `.s` with an explicit `.thumb` or `.arm` directive.
  Never pass `-nointerworking`: it fixes ov004 and breaks ov002.
- **Tier:** mwldarm 2.0/sp1p5.
- **Source:** `docs/research/ov004-thunk-section-fix.md` and
  `docs/research/codegen-walls.md` C-31.

### `Undefined: "func_<addr>"` from a `bl`

- **See:** the link fails on a call into an address that several overlays
  share.
- **Cause:** dsd cannot tell which overlay the call targets.
- **Do:** if you can prove the target, name it in that overlay's `symbols.txt`,
  make the line in `relocs.txt` say that overlay, and call it by name.
  Otherwise record the attempt in the ledger and leave the function as it was. A
  hand-encoded `.word` gives the right bytes, but fails the reference check
  wherever the original has a relocation.
- **Tier:** none (analysis).
- **Source:** `docs/research/codegen-walls.md` C-32.

## What a symptom means

From two studies of 23 December 2026: one watched the compiler at work, the
other compared public projects. The last column names a function that shows it.

| You see | It means | Example |
|---|---|---|
| A global word stays in a register through a loop (2.0) | It is a variable of its own, not a member of a struct | `Save_CheckBackup` |
| Several variables share one address word | The original file defines them; 2.0 then stores all but the last in reverse order, and the last one after them | `Save_CheckBackup` |
| `rsb` reads a register that nothing sets | 2.0/sp1p2 loses a term of `(x << 12) * 255`. Write that expression and use `.sp1p2.c` | `Ov000_TurnHue` |
| An address is held over a call, outside a loop | It is a string literal written in place. The address of anything else, the same text as an `extern` array included, is formed again | `Ov002_LoadDialogCursor` |
| An address is loaded again inside a loop | It is a local pointer to the table that got no register | `SpriteList_AddAnimation` |
| Constants stay inside a loop (1.2) | More than one block enters the loop, or it is not entered directly | `Gpi_ExchangePeerMessages` |
| Constants have left a loop that should keep them | A call in the loop passes an address as `int`. Declare the parameter as a pointer | `Gpi_ExchangePeerMessages` |
| Two loads keep their source order against the scheduler | Both are `volatile` | `DwcMatch_QueryServers` |
| An address is split into two parts | The parts show the real structure inside the structure | `Wifi_OnFriendRemoved` |
| The right side of a sum comes first (1.2) | That is the compiler's order of evaluation | `GetCharIndex1D` |
| Load, store, load, store before a call | The arguments are separate | `Gpi_ExchangePeerMessages`, call of `Gpi_HandleTransferHeader` |
| Load, load, store, store before a call | A structure is copied or passed by value | `Gpi_ExchangePeerMessages`, `callback` |
| A test whose result is not used | An `if` whose body was compiled out | `Story_HandleChapter45`, `Ov002_UpdateTurnPlayerStub` |
| One instruction that C cannot express, such as `clz` | A one-line inline helper in the original, not a function in assembly. The owner allowed one, `CountLeadingZeros`; the fake-match lint fails any other | `NNS_G2dCharCanvasInitForOBJ1D` |

## Source shape

### Pool words: one too many, or one too few

- **See:** the target loads the same address from one pool word where you get
  two, or from two words where you get one.
- **Cause:** mwcc deduplicates pool literals by symbol.
- **Do:** to get one word, use one global, not two views of it, and try
  `.legacy_sp3.c`. To get two, define the object with an initialiser in the
  same file, above the functions, as [matching-recipes.md](matching-recipes.md)
  section 1 shows. An alias symbol does not do it.
- **Tier:** one word is `.legacy_sp3.c`; two words is 2.0.
- **Source:** `docs/research/codegen-walls.md` C-24 and C-27.

### Predicated instead of branched, or the reverse

- **See:** `moveq`/`addne` runs where the target branches, or the reverse.
- **Cause:** mwcc if-converts short bodies. The spelling of the test matters:
  `if (!p)` and `if (p == 0)` compile differently. Conditional moves follow
  the source's true-branch order.
- **Do:** try `!p`; flip the ternary or the guard polarity; use `goto` to a
  shared tail where the target branches to it. Each guard in a function can
  need a different form.
- **Tier:** 2.0 mainly.
- **Source:** `docs/research/codegen-walls.md` C-1, C-29 and C-55, and
  `docs/research/reshape-recipes/lever-payoff.md` ranks 1, 12, 13 and 17.

### A load the target repeats is missing

- **See:** the target reads a field twice, or again right after storing it;
  you get one load.
- **Cause:** common-subexpression elimination, even with no aliasing. It does
  not merge two reads if only one of them goes through a pointer to `const`.
- **Do:** for one field read twice in a row, read it once through a `const`
  pointer, as a small inline accessor does: `getIndex` in `Sound_UpdatePlayback`.
  Without the `const` there, one load is gone. If the original repeats the load
  in several functions, make that one struct member `volatile`, not the whole
  struct or pointer (`type` of the match record in `Dwc_HandlePeerDisconnect`). Re-reading through an output
  pointer, not a local, does the same for out-parameters.
- **Tier:** all.
- **Source:** `docs/research/codegen-walls.md` C-3 and C-73, and
  `docs/research/reshape-recipes/lever-payoff.md` rank 2.

### Same instructions, different registers

- **See:** a register-letter swap and nothing else.
- **Cause:** the allocator follows fixed rules. Values are numbered: first the
  parameters, then the optimiser's temporaries, the named locals (2.0: the
  first declared gets the highest number; 1.2: the last declared) and the
  unnamed temporaries. Higher numbers choose first and take the lowest free
  register.
- **Do:** reorder the declarations to the target's order, swap commutative
  operands, keep the incoming arguments live the way the target does, cast
  pointer arithmetic to integers to control the base register. If the swap
  survives a few tries, more variants do not help, but it is no dead end
  either: the cause is then mostly outside the function's own text. Check the
  declarations of the callees, whether a variable belongs to this file, and
  the other compiler tiers.
- **Tier:** all.
- **Source:** `docs/research/codegen-walls.md` C-56, C-57, C-81, P-4, P-11 and
  P-15.

### Shifts and masks come out wrong

- **See:** one `and` where the target has `lsl`/`lsr`, or the reverse; a
  modulo that is a `mul` where the target has `smull`.
- **Cause:** mwcc rewrites masks and shift pairs in its own preferred form.
- **Do:** use a real C bitfield to get the shift pair, `unsigned char` rather
  than `& 0xff` to keep the byte mask, and write `%` directly rather than
  expanding it by hand.
- **Tier:** 2.0.
- **Source:** `docs/research/codegen-walls.md` C-17, C-22, C-52 and C-53.

### A `switch` from a jump table is off by one everywhere

- **See:** very low match on a function whose dispatch is
  `addls pc, pc, idx, lsl #2`.
- **Cause:** ARM reads `pc` as the instruction's address plus 8, so case 0 is
  the table's second row.
- **Do:** read the table from one row after the dispatch instruction.
- **Tier:** all.
- **Source:** `docs/research/codegen-walls.md` C-47.

### An offset above 0xfff is stored to the wrong address

- **See:** the target does `add` then `str [rN, #off]`; your compile folds
  both into one `str` whose offset has lost its high bits.
- **Cause:** a 2.0 constant-folding bug; no C spelling tried avoids it.
- **Do:** ship the function as `.s`.
- **Tier:** 2.0.
- **Source:** `docs/research/codegen-walls.md` P-41.

## Writing `.s`

- **See:** assembler errors, or a `.s` that breaks bytes in other modules.
- **Cause:** mwasmarm takes `swi 0x...` and coprocessor operands without `#`.
  `ldr rN, =data_label` pseudo-ops place literal pools differently from mwcc,
  which once broke every module in the rebuild.
- **Do:** start from an existing `.s`: `src/main/Div.s` for a SWI,
  `src/main/MIi_UncompressBackward.s` for coprocessor access. Write literal pools out
  by hand.
- **Tier:** mwasmarm 2.0/sp1p5.
- **Source:** `docs/research/codegen-walls.md` C-8 and
  `docs/research/sp3-routing-decision.md`.
