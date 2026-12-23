/* and r3, r3, #0xff
 *     and r2, r2, #0xff
 *     orr r2, r3, r2, lsl #0x8
 *     mov r3, r2, lsl #0x10
 *     mov r2, r1
 *     ldr ip, =func_ov002_0226ac08
 *     mov r3, r3, lsr #0x10
 *     mov r1, #0x9
 *     bx  ip
 */

extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

asm void func_ov002_0226af1c(int p, int q, int b, int c) {
    nofralloc
    and r3, r3, #0xff
    and r2, r2, #0xff
    orr r2, r3, r2, lsl #0x8
    mov r3, r2, lsl #0x10
    mov r2, r1
    ldr ip, =func_ov002_0226ac08
    mov r3, r3, lsr #0x10
    mov r1, #0x9
    bx  ip
}
