/* The size is in bytes. Each iteration copies one word. */
asm void Copy32(const void *src, void *dst, int size) {
    nofralloc
    add     ip, r1, r2
loop_top:
    cmp     r1, ip
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt     loop_top
    bx      lr
}
