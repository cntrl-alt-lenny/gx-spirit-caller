extern char *data_021a17d4;

void *NNSi_G2dGetCellTransferState(int idx) {
    return data_021a17d4 + idx * 0x30;
}
