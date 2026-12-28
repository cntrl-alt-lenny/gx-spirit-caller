/* MBi_SetScanParamAt6: write u16 to gMbScanParam+0x6.
 *
 * Final residual from brief 017's 41-member cluster (PR #247 + #248
 * matched 34). 3-insn 0x10 with a shape distinct from the other 4 in
 * the cluster.
 */

extern char gMbScanParam[];

void MBi_SetScanParamAt6(unsigned int v) {
    *(unsigned short *)(gMbScanParam + 0x6) = (unsigned short)v;
}
