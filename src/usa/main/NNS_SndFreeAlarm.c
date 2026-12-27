extern unsigned int data_021a4774;

void NNS_SndFreeAlarm(int bit) {
    data_021a4774 &= ~(1u << bit);
}
