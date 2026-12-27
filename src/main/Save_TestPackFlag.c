extern char data_02105f3c[];

int Save_TestPackFlag(unsigned int bit) {
    return *(int *)(data_02105f3c + 0x874) & (1 << bit);
}
