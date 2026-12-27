extern int data_021a4850;

int NNS_SndLockCapture(int a0) {
    if (a0 & data_021a4850) {
        return 0;
    }
    data_021a4850 |= a0;
    return 1;
}
