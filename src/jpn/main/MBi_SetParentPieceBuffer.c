/* MBi_SetParentPieceBuffer: store arg to global, then tail-call MI_CpuFill8(0, 0x21c).
 *
 * Note: r0 is preserved across the str so the callee receives the original
 * arg as r0 (= data_021a9844's new value). r1/r2 set to 0/0x21c as constants.
 */

extern int MI_CpuFill8(int a, int b, int c);
extern int data_021a9844;

int MBi_SetParentPieceBuffer(int v) {
    data_021a9844 = v;
    return MI_CpuFill8(v, 0, 0x21c);
}
