extern char *data_021a18b4;

void *NNSi_G2dGetCellTransferState(int idx) {
    return data_021a18b4 + idx * 0x30;
}
