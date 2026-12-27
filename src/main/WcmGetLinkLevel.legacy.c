extern unsigned int WCMi_GetRssiAverage(void);

int WcmGetLinkLevel(void) {
    unsigned int v = WCMi_GetRssiAverage();
    int r = 0;
    if (v >= 0x1c) {
        r = 3;
    } else if (v >= 0x16) {
        r = 2;
    } else if (v >= 0x10) {
        r = 1;
    }
    return r;
}
