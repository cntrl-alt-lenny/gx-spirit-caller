extern unsigned char data_021a4874[];
extern void NNSi_SndPlayerStopSeq(void *player, int frames);

void NNS_SndPlayerStopSeqAll(int param) {
    int i;
    char *entry = (char *)data_021a4874;

    for (i = 0; i < 0x10; i++) {
        if (*(unsigned char *)(entry + 0x2c) != 0) {
            NNSi_SndPlayerStopSeq(entry, param);
        }
        entry += 0x44;
    }
}
