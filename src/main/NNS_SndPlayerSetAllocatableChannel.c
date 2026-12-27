extern char data_021a4cd0[];

void NNS_SndPlayerSetAllocatableChannel(int idx, int arg) {
    *(int *)(data_021a4cd0 + idx * 0x24) = arg;
}
