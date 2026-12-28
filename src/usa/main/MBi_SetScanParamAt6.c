/* MBi_SetScanParamAt6: write u16 to gMbScanParam+0x6. */

extern char gMbScanParam[];

void MBi_SetScanParamAt6(unsigned int v) {
    *(unsigned short *)(gMbScanParam + 0x6) = (unsigned short)v;
}
