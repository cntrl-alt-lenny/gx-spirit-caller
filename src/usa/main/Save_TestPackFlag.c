extern char data_02105e5c[];

int Save_TestPackFlag(unsigned int bit) {
    return *(int *)(data_02105e5c + 0x874) & (1 << bit);
}
