/* GXS_SetGraphicsMode: bitfield insert at hardware reg 0x04001000 — replace
 * low 3 bits of `*0x04001000` with `arg`.
 */

void GXS_SetGraphicsMode(unsigned int v) {
    volatile unsigned int *p = (volatile unsigned int *)0x04001000;
    *p = (*p & ~0x7u) | v;
}
