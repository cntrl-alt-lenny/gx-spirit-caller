/* INITi_CpuClear32: 4-byte-stride memory fill, identical body to Fill32.
 * Ships as asm rather than natural C for the same reason: mwcc doesn't
 * emit the stmltia (predicated store-multiple, single register) form.
 */

asm void INITi_CpuClear32(int value, void *dst, int size) {
    nofralloc
    add     ip, r1, r2
clearWords:
    cmp     r1, ip
    stmltia r1!, {r0}
    blt     clearWords
    bx      lr
}
