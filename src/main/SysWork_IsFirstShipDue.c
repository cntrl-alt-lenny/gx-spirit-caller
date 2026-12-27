extern char *GetSystemWork(void);

int SysWork_IsFirstShipDue(int arg) {
    char *state;

    state = GetSystemWork();
    if (arg != 0) {
        goto zero;
    }
    {
        unsigned int v = *(int *)(state + 0x8e4);
        unsigned int byte2 = (v << 8) >> 24;

        if (byte2 >= 0xf) {
            return 1;
        }
    }
zero:
    return 0;
}
