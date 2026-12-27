extern unsigned int data_021a4850;

void NNS_SndUnlockCapture(unsigned int mask) {
    data_021a4850 &= ~mask;
}
