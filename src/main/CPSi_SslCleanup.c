/* CPSi_SslCleanup: tail-call MI_CpuFill8(&data_021a071c, 0, 0x170).
 *
 *     ldr ip, .L_020745f4    ; MI_CpuFill8
 *     ldr r0, .L_020745f8    ; data_021a071c
 *     mov r1, #0x0
 *     mov r2, #0x170
 *     bx  ip
 */

extern int MI_CpuFill8(void *p, int a, int b);

extern char data_021a071c[];

int CPSi_SslCleanup(void) {
    return MI_CpuFill8(data_021a071c, 0, 0x170);
}
