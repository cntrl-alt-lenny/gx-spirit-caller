extern unsigned int data_021a4770;

void NNS_SndUnlockCapture(unsigned int mask) {
    data_021a4770 &= ~mask;
}
