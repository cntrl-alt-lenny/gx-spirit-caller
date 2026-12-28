# Recipes: what the default compiler (mwccarm 2.0/sp1p5) needs

Every proof below was compared word for word with the EUR ROM and passes
`tools/fastmatch.py eur <file>`.

Exit code 3 of that tool ("PARTLY CHECKED") is not a match yet: do what its NEXT
STEP line says. For an open overlay, show which one is meant and correct
relocs.txt; for a short section, check the size of the last object. Then build
the ROM: only its SHA-1 is proof. The tool cannot see a vanished name or a
missing alignment when the other file concerned is not built yet.

## 1. Two pool words with the same address (C-34)

**Rule.** Define the object in the same file, above the function, **with an
initialiser**: `Pool data_X = {0};`. Field reads then go through the section
(`.bss+0`) and `&data_X` goes through the symbol (`data_X+0`): two pool words.

```c
typedef struct { void *task; int count; } Pool;
Pool data_0219a8e4 = {0};            /* not extern, not a plain `Pool x;` */
extern void Task_InvokeLocked(void *p);

int Script_FreeLightPool(void) {
    Pool *pool = &data_0219a8e4;     /* pool word 2: data_0219a8e4 */
    if (pool->task != 0) {           /* pool word 1: .bss          */
        Task_InvokeLocked(pool->task);
        pool->task = 0;
    }
    return 1;
}
```

Proof: `Script_FreeLightPool` in `src/main/Script_InitLightPool.c`. The same form is used in
`src/main/func_02006950.c`, `Script_InitCameraPool.c`, `Script_InitModelPool.c`, `Script_InitBackgroundPool.c`, `Script_InitSpritePool.c`,
`Script_InitEffectPool.c` and `src/overlay008/ov008_copies_page.c`, `ov008_opening_page.c`.

- `extern`, a plain `Pool x;`, `static Pool x;`, or a definition below the function never split.
- Non-zero data works the same through `.data` (`Ov006_FindTouchedInList`, `Ov016_AddMenuSprites`).
- Use one local pointer. No casts, `restrict`, alias symbols or raw addresses: old
  drafts carry these as workarounds and they are what stops the match.
- Prefer `table[i].id` to a walking pointer in search loops.
- Every function that uses the object and sits next to it belongs in the same file. If
  the ROM pool names the object AND a label inside it, merging also makes the reference check
  pass, but only because the check cannot see labels inside a unit. **So merge data into a unit
  only with evidence that the whole range is one object**: the code clears it with one constant
  size, reaches the same field through the base register, or indexes it with one stride. Write
  that evidence in the file. Without it, leave the data in its own units.
- If a function in another file names an inner label, that label must stay a symbol of its own,
  so the object stays split. Say so in the file (`src/main/Script_InitModelPool.c`).
- Wiring: one delinks entry with `.text` and `.bss` (or `.data`) ranges; cut the object
  out of the `bss/*.s` file.

## 2. Maths helpers: write the operator, not the call

**Rule.** The compiler calls its own helpers by name (`_u32_div_f`, `_dls`, `_deq`).
Once symbols.txt has the real name, write `/`, `%`, `<`, `==`.

```c
do {
    digit = value % base;            /* was: func_020b3a7c(value, base) */
    value /= base;                   /* one call gives both results     */
    if (digit < 10) digit += '0';
    else digit += 0x37;
    *--p = digit;
} while (value != 0);
```

Proof: `long2str`, `long2str__wide` (`/ %`); `float2str`, `float2str__wide` (`<` on doubles).
A `<` on doubles answers in the CPU flags (`bl _dls; bcs`), so no explicit call can ever match it.

| EUR address | Name | | EUR address | Name |
|---|---|---|---|---|
| 020b1964 | `_dadd` | | 020b2ab4 | `_dls` |
| 020b23a0 | `_dsub` | | 020b2b50 | `_deq` |
| 020b2978 | `_dgr` | | 020b2bdc | `_dneq` |
| 020b2a10 | `_dleq` | | 020b3a7c | `_u32_div_f` |

Seen but not renamed: 020b3870 = `_s32_div_f` (one draft; 151 files use the old name).
In the maths library itself (`__ieee754_pow`, `__dec2num`) keep explicit calls: operators
change the register order there.

## 3. Right bytes, "wrong symbol"

**Rule.** If the ROM names a label inside or just after an object, try declaring that label itself.

```c
extern u16 gWideEmptyString[];          /* fallback for a wide string */
extern u16 gWideFormatNullString[];          /* fallback for a byte string, 4 bytes on */
...
if (!text)  text  = gWideEmptyString;
if (!bytes) bytes = (char *)gWideFormatNullString;    /* not gWideEmptyString + 2 */
```

Proof: `__wpformatter`, `__ieee754_pow`, `GsServerList_ConnectToListServer`. It does not always work: some labels
fall inside a real array or struct and are not variables. Leave such a function in assembly.

## 4. Try all four compiler tiers before calling a draft stuck

Fourteen "stuck" drafts were exact on another tier: `GsServerList_ConnectToListServer` (`.legacy_sp3.c`),
`OS_GetLowEntropyData` (`.legacy.c`) and twelve on `.sp1p2.c`, such as `Text_DrawOwnGlyph`. See "One word
too long on 2.0/sp1p5" in [compiler-quirks.md](compiler-quirks.md).

## 5. Changing one bit of a 16-bit hardware register

**Rule.** Read it into a `u16` local, change the local, write it back. `REG &= x` lets the
compiler move the next call's arguments above the write; the local stops that.

```c
#define REG16(a) (*(volatile u16 *)(a))
...
{
    u16 power = REG16(0x04000304);
    power |= 0x8000;                 /* not REG16(0x04000304) |= 0x8000 */
    REG16(0x04000304) = power;
}
GX_SetGraphicsMode(1, 0, 0);
```

Proof: `Ov017_InitCloset`. No effect on the drafts of ov022_021aa758 or ov002_0229f9a4.
