/* func_0207da8c: copy-and-zero — load int from offset 0x18, store at
 * offset 0x24, then zero the int at offset 0x2c (= substruct base
 * 0x24 + 8).
 *
 *     ldr  r1, [r0, #0x18]
 *     add  r2, r0, #0x24                   ; r2 = substruct ptr
 *     str  r1, [r0, #0x24]                 ; first store via folded offset
 *     mov  r0, #0x0
 *     str  r0, [r2, #0x8]                  ; second store via cached substruct base
 *     bx   lr
 *
 * Routing: `.legacy.c` -> mwcc 1.2/sp2p3.
 */

void func_0207da8c(void *p) {
    void *sub = (void *)((char *)p + 0x24);
    *(unsigned int *)sub = *(unsigned int *)((char *)p + 0x18);
    *(unsigned int *)((char *)sub + 0x8) = 0;
}
