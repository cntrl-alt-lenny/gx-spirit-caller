extern int *NNSi_G2dGetCellTransferState(int idx);

void NNS_G2dSetCellTransferStateRequested(int handle, int a1, int a2) {
    int *p = NNSi_G2dGetCellTransferState(handle);

    p[9] = -1;
    p[10] = a1;
    p[11] = a2;
}
