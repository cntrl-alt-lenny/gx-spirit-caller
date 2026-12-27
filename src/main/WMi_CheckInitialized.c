extern unsigned short data_021a8d28;

int WMi_CheckInitialized(void) {
    if (data_021a8d28 != 0) {
        return 0;
    }
    return 3;
}
