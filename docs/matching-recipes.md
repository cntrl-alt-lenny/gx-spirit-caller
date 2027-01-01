# Recipes: what the default compiler (mwccarm 2.0/sp1p5) needs

Forms of C that look odd in the finished files and are there to match. Know them before you tidy such
a file, and use them when a function that you rewrote no longer matches.

Check with `tools/fastmatch.py eur <file>`. Its exit code 3 ("PARTLY CHECKED") is not a match: do what
its NEXT STEP line says. For an open overlay, show which one is meant and correct relocs.txt; for a
short section, check the size of the last object. Then build the ROM: only its SHA-1 is proof. The tool
cannot see a vanished name or a missing alignment when the other file concerned is not built yet.

## 1. Two pool words with the same address

**Rule.** Define the object in the same file, above the function, **with an
initialiser**: `Pool gPool = { 0 };`. Field reads then go through the section
(`.bss+0`) and `&gPool` goes through the symbol (`gPool+0`): two pool words.

```c
/* Excerpt: the includes are in src/main/Script_InitLightPool.c. */
typedef struct { ScriptLightSet *entries; int count; } ScriptLightPool;
ScriptLightPool gScriptLightPool = { 0 };        /* not extern, not a plain `Pool x;` */

int Script_FreeLightPool(void) {
    ScriptLightPool *pool = &gScriptLightPool;   /* pool word 2: gScriptLightPool */
    if (pool->entries != 0) {                    /* pool word 1: .bss             */
        Memory_FreeBlock(pool->entries);
        pool->entries = 0;
    }
    return 1;
}
```

Example: `Script_FreeLightPool` in `src/main/Script_InitLightPool.c`. The same form is used in
`src/main/Memory_Init.c`, `Script_InitCameraPool.c`, `Script_InitModelPool.c`, `Script_InitBackgroundPool.c`, `Script_InitSpritePool.c`,
`Script_InitEffectPool.c` and `src/overlay008/ov008_copies_page.c`, `ov008_opening_page.c`.

- `extern`, a plain `Pool x;`, `static Pool x;`, or a definition below the function never split.
- Non-zero data works the same through `.data` (`gOv006_ListArea` in `Ov006_FindTouchedInList.c`,
  `gOv016_MenuButtons` in `ov016_menu.c`).
- Use one local pointer. No casts, `restrict`, alias symbols or raw addresses: they stop the match.
- Prefer `table[i].id` to a walking pointer in search loops.
- Every function that uses the object and sits next to it belongs in the same file. If
  the ROM pool names the object AND a label inside it, merging also makes the reference check
  pass, but only because the check cannot see labels inside a unit. **So merge data into a unit
  only with evidence that the whole range is one object**: the code clears it with one constant
  size, reaches the same field through the base register, or indexes it with one stride. Write
  that evidence in the file. Without it, leave the data in its own units.
- If a function in another file names an inner label, that label stays a symbol of its own and the
  object stays split. Say so in the file. The exception is an object that the original code proves
  to be one: with a line in `config/<region>/proven_objects.txt`, `base + offset` counts as the
  label. Propose the line with its evidence. A Verifier confirms it, and only Brain commits it
  ([AGENTS.md](../AGENTS.md)).
- In `delinks.txt` the file has one entry, with its `.text` and its `.bss` (or `.data`) range. If you
  move an object into it, cut the object out of the `bss/*.s` file that had it.

## 2. Maths helpers: write the operator, not the call

**Rule.** The compiler calls its own helpers by name (`_u32_div_f`, `_dls`, `_deq`).
Write `/`, `%`, `<`, `==`.

```c
do {
    digit = value % base;            /* not _u32_div_f(value, base)     */
    value /= base;                   /* one call gives both results     */
    if (digit < 10) digit += '0';
    else digit += 0x37;              /* 'A' and up; the real loop adds 0x57 for %x */
    *--p = digit;
} while (value != 0);
```

Example: `long2str`, `long2str__wide` (`/ %`); `float2str`, `float2str__wide` (`<` on doubles).
A `<` on doubles answers in the CPU flags (`bl _dls; bcs`), so no explicit call can ever match it.

| EUR address | Name | | EUR address | Name |
|---|---|---|---|---|
| 020b1964 | `_dadd` | | 020b2ab4 | `_dls` |
| 020b23a0 | `_dsub` | | 020b2b50 | `_deq` |
| 020b2978 | `_dgr` | | 020b2bdc | `_dneq` |
| 020b2a10 | `_dleq` | | 020b3870 | `_s32_div_f` |
| | | | 020b3a7c | `_u32_div_f` |

In the maths library itself plain operators can change the register order. `__ieee754_pow` keeps
explicit calls; `__dec2num` has `/` and `*` inside small inline functions.

## 3. Right bytes, "wrong symbol"

**Rule.** If the ROM names a label inside or just after an object, try declaring that label itself.

```c
extern unsigned short gWideEmptyString[2];   /* fallback for a wide string */
extern char gWideFormatNullString[4];        /* fallback for a byte string, 4 bytes on */
...
if (!text)  text  = gWideEmptyString;
if (!bytes) bytes = gWideFormatNullString;   /* not gWideEmptyString + 2 */
```

Example: `__wpformatter`, `__ieee754_pow`, `GsServerList_ConnectToListServer`. It does not always work: some
labels fall inside a real array or struct and are not variables. If the object is in another file, it
then needs a proven line (section 1). Packed file names that only tables reach have a list of their
own, `file_name_blocks.txt` ([BUILD.md](../BUILD.md#the-checker)).

## 4. Try the other compiler tiers before you reshape the C

The same C can be exact on another tier: `GsServerList_ConnectToListServer` (`.legacy_sp3.c`),
`OS_GetLowEntropyData` (`.legacy.c`), `Text_DrawOwnGlyph` (`.sp1p2.c`). Thumb code has a tier of its
own, `.thumb.c`. See "One word too long on 2.0/sp1p5" in [compiler-quirks.md](compiler-quirks.md).

## 5. Changing one bit of a 16-bit hardware register

**Rule.** Read it into a `u16` local, change the local, write it back. `REG &= x` lets the
compiler move the next call's arguments above the write; the local stops that.

```c
{
    u16 power = REG_POWCNT1;

    power |= LCD_SWAP;               /* not REG_POWCNT1 |= LCD_SWAP */
    REG_POWCNT1 = power;
}
GX_SetGraphicsMode(1, 0, 0);
```

Example: `Ov017_InitCloset`. It is not needed everywhere: `Ov022_InitGameOver` matches with
`REG_POWCNT1 |= LCD_SWAP`.
