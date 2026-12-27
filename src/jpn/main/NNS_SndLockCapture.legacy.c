extern int data_021a4770;

int NNS_SndLockCapture(int a0) {
    if (a0 & data_021a4770) {
        return 0;
    }
    data_021a4770 |= a0;
    return 1;
}
