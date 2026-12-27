extern unsigned int data_021a4854;

void NNS_SndFreeAlarm(int bit) {
    data_021a4854 &= ~(1u << bit);
}
