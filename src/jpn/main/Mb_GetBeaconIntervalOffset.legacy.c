extern void OS_GetMacAddress(unsigned char *out);

unsigned int Mb_GetBeaconIntervalOffset(void) {
    unsigned char mac[12];
    unsigned int sum;
    int i;
    OS_GetMacAddress(mac);
    for (i = 0, sum = 0; i < 6; i++) {
        sum += mac[i];
    }
    return ((sum + *(unsigned int *)0x027ffc3c) * 7) % 20;
}
