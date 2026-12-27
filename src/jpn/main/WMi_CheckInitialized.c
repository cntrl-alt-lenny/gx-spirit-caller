extern unsigned short data_021a8c48;

int WMi_CheckInitialized(void) {
    if (data_021a8c48 != 0) {
        return 0;
    }
    return 3;
}
