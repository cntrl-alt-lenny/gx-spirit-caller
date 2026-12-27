extern char *GetSystemWork(void);
extern int Duelist_ListClosetItems(int duelist, void *items);
extern int Duelist_GetMissingItems(int duelist);
extern int Spirit_GetEffect(int id);
extern int Duelist_GetDuelCount(int duelist);
extern signed char data_020b5a8c[];

int Duelist_GetClosetItemChance(int i) {
    unsigned char buf[4];
    int mask;
    int j;
    int bit;
    int r4;
    int q;
    signed char *entry;
    signed char field6;

    (void) GetSystemWork();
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
    entry = data_020b5a8c + i * 7;
    q = Duelist_GetDuelCount(i) / 10;
    field6 = entry[6];
    return q + field6 + r4;
}
