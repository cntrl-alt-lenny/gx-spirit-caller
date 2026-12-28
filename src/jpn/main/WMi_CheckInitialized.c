extern unsigned short gWmInitialized;

int WMi_CheckInitialized(void) {
    if (gWmInitialized != 0) {
        return 0;
    }
    return 3;
}
