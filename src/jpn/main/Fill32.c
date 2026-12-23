/* Fill32: 4-byte-stride memory fill. Arg convention: (value, dest,
 * size_bytes). r0 = fill value, r1 = dest pointer, r2 = count in bytes.
 * Loop writes 4 bytes per iteration. size_bytes is expected to be a
 * multiple of 4 — callers guarantee alignment.
 */

asm void Fill32(int value, void *dst, int size) {
    nofralloc
    add     ip, r1, r2
loop_top:
    cmp     r1, ip
    stmltia r1!, {r0}
    blt     loop_top
    bx      lr
}
