extern char data_021a4ccc[];

void NNS_SndPlayerSetPlayableSeqCount(int idx, int v) {
    *(int *)(data_021a4ccc + idx * 0x24) = (unsigned short)v;
}
