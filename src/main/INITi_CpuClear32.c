/* Fills `size` bytes with a word, like Fill32. In assembly because no C gives the original's
 * code. */

asm void INITi_CpuClear32(int value, void *dst, int size) {
    nofralloc
    add     ip, r1, r2
clearWords:
    cmp     r1, ip
    stmltia r1!, {r0}
    blt     clearWords
    bx      lr
}
