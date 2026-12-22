# Recipes: what the default compiler (mwccarm 2.0/sp1p5) needs

Every proof below was compared word for word with the EUR ROM and passes
`tools/fastmatch.py eur <file>`.

## 1. Two pool words with the same address (C-34)

**Rule.** Define the object in the same file, above the function, **with an
initialiser**: `Pool data_X = {0};`. Field reads then go through the section
(`.bss+0`) and `&data_X` goes through the symbol (`data_X+0`): two pool words.

```c
typedef struct { void *task; int count; } Pool;
Pool data_0219a8e4 = {0};            /* not extern, not a plain `Pool x;` */
extern void Task_InvokeLocked(void *p);

int func_02023fec(void) {
    Pool *pool = &data_0219a8e4;     /* pool word 2: data_0219a8e4 */
    if (pool->task != 0) {           /* pool word 1: .bss          */
        Task_InvokeLocked(pool->task);
        pool->task = 0;
    }
    return 1;
}
```

Proof: `func_02023fec` in `src/main/func_02023f7c.c`, plus 13 of the 28 functions on the list (files in REPORT.md).

- `extern`, a plain `Pool x;`, `static Pool x;`, or a definition below the function never split.
- Non-zero data works the same through `.data` (`func_ov006_021be948`, `func_ov016_021b2d4c`).
- Use one local pointer. No casts, `restrict`, alias symbols or raw addresses: old
  drafts carry these as workarounds and they are what stops the match.
- Prefer `table[i].id` to a walking pointer in search loops.
- Every function that uses the object and sits next to it belongs in the same file. If
  the ROM pool names the object AND a label inside it, merging also fixes the reference check.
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

Proof: `func_020a7ac0`, `func_020ad438` (`/ %`); `func_020a85ec`, `func_020ade28` (`<` on doubles).
A `<` on doubles answers in the CPU flags (`bl _dls; bcs`), so no explicit call can ever match it.

| EUR address | Name | | EUR address | Name |
|---|---|---|---|---|
| 020b1964 | `_dadd` | | 020b2ab4 | `_dls` |
| 020b23a0 | `_dsub` | | 020b2b50 | `_deq` |
| 020b2978 | `_dgr` | | 020b2bdc | `_dneq` |
| 020b2a10 | `_dleq` | | 020b3a7c | `_u32_div_f` |

Seen but not renamed: 020b3870 = `_s32_div_f` (one draft; 151 files use the old name).
In the maths library itself (`func_020aeeac`, `func_020b1188`) keep explicit calls: operators
change the register order there.

## 3. Right bytes, "wrong symbol"

**Rule.** If the ROM names a label inside a table, try declaring that label itself.

```c
extern struct Entry data_ov002_022c8368[];   /* the table               */
extern struct Entry data_ov002_022c836c[];   /* same table, field at +4 */
...
id   = data_ov002_022c8368[i].id;
flag = data_ov002_022c836c[i].id;            /* was data_..8368[i].flag */
```

Proof: `func_ov002_02264b84`, `func_020ae474`, `func_020aeeac`, `func_02090330`, `func_0206b0c4`.
It does not always work: see "Labels that are not variables" in REPORT.md.

## 4. Try all three compiler tiers before calling a draft stuck

Three "stuck" drafts were exact on an older tier: `func_0206b0c4` (`.legacy_sp3.c`),
`func_02090330` and `func_02093b00` (`.legacy.c`).

## 5. Changing one bit of a 16-bit hardware register

**Rule.** Read it into a `u16` local, change the local, write it back. `REG &= x` lets the
compiler move the next call's arguments above the write; the local stops that.

```c
#define REG16(a) (*(volatile u16 *)(a))
...
{
    u16 power = REG16(0x04000304);
    power = power & ~0x8000;         /* `power &= ~0x8000` did not match here */
    REG16(0x04000304) = power;
}
func_0208c8cc(1, 0, 0);
```

Proof: `func_ov020_021abbe8` (`proven/`, from 70 wrong words to 0) and, setting the bit with
`power |= 0x8000`, `func_ov017_021b22ec` (wired). No effect on ov022_021aa758 or ov002_0229f9a4.
