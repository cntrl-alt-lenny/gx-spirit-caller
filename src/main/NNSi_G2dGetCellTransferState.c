extern char *gG2dCellTransferStates;

void *NNSi_G2dGetCellTransferState(int idx) {
    return gG2dCellTransferStates + idx * 0x30;
}
