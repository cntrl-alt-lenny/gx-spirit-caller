extern char data_021a4bec[];

void NNS_SndPlayerSetPlayableSeqCount(int idx, int v) {
    *(int *)(data_021a4bec + idx * 0x24) = (unsigned short)v;
}
