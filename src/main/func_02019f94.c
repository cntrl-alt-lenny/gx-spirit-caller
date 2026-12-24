extern char *GetSystemWork(void);
extern int Duelist_ListClosetItems(int i, void *buf);
extern int Duelist_GetMissingItems(int i);
extern int Spirit_GetEffect(int a);
extern int Duelist_GetDuelCount(int i);

extern signed char data_020b5b80[];

int func_02019f94(int i) {
    unsigned char buf[4];
    int mask;
    int j;
    int bit;
    int r4;
    int q;
    signed char *entry;
    signed char field6;

    (void)GetSystemWork();
    r4 = 0;
    Duelist_ListClosetItems(i, buf);
    mask = Duelist_GetMissingItems(i);

    for (bit = 1, j = r4; j < 2; j++, bit <<= 1) {
        if (mask & bit) {
            if (buf[j] >= 0x11) {
                r4 = Spirit_GetEffect(0xe);
            } else {
                r4 = Spirit_GetEffect(0xf);
            }
            break;
        }
    }

    entry = data_020b5b80 + i * 7;
    q = Duelist_GetDuelCount(i) / 10;
    field6 = entry[6];
    return q + field6 + r4;
}
