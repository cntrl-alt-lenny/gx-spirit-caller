/* MBi_SetParentPieceBuffer: store arg to global, then tail-call MI_CpuFill8(0, 0x21c).
 *
 *     ldr r3, .L_020a5d6c    ; data_021a9924
 *     ldr ip, .L_020a5d70    ; MI_CpuFill8
 *     mov r1, #0x0
 *     mov r2, #0x21c
 *     str r0, [r3, #0x0]
 *     bx  ip
 *
 * Note: r0 is preserved across the str so the callee receives the original
 * arg as r0 (= data_021a9924's new value). r1/r2 set to 0/0x21c as constants.
 */

extern int MI_CpuFill8(int a, int b, int c);
extern int data_021a9924;

int MBi_SetParentPieceBuffer(int v) {
    data_021a9924 = v;
    return MI_CpuFill8(v, 0, 0x21c);
}
