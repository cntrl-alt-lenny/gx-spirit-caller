extern unsigned int data_021a4774;

int NNS_SndAllocAlarm(void) {
    int i;
    unsigned int bit = 1;

    for (i = 0; i < 8; i++) {
        if (!(data_021a4774 & bit)) {
            data_021a4774 |= bit;
            return i;
        }
        bit <<= 1;
    }
    return -1;
}
