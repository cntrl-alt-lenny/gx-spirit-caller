/* NNS_G2dSetCellTransferStateRequested: p = NNSi_G2dGetCellTransferState(a0); p->f24 = -1; p->f28 = a1; p->f2c = a2.
 * legacy_sp3 tier (1.2/sp4). */
extern int *NNSi_G2dGetCellTransferState(int);
void NNS_G2dSetCellTransferStateRequested(int a0, int a1, int a2){
    int *p = NNSi_G2dGetCellTransferState(a0);
    p[9] = -1;
    p[10] = a1;
    p[11] = a2;
}
