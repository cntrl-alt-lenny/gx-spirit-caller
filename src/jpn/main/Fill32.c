/* The size is in bytes. Each iteration fills one word. */
asm void Fill32(int value, void *dst, int size) {
    nofralloc
    add     ip, r1, r2
loop_top:
    cmp     r1, ip
    stmltia r1!, {r0}
    blt     loop_top
    bx      lr
}
