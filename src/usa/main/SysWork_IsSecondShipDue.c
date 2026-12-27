extern char *GetSystemWork(void);

int SysWork_IsSecondShipDue(int arg) {
    char *state;
    unsigned int bit11;
    unsigned int byte2;

    state = GetSystemWork();
    bit11 = ((unsigned int)(*(int *)(state + 0x8f8)) << 20) >> 31;
    if (!bit11) {
        goto zero;
    }
    byte2 = ((unsigned int)(*(int *)(state + 0x8e4)) << 8) >> 24;
    if (byte2 < 0xf) {
        goto zero;
    }
    if (arg == 6) {
        return 1;
    }
zero:
    return 0;
}
