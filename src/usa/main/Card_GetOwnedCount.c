extern unsigned char data_02105ae0[];
extern int Card_GetIndex(int);

unsigned char Card_GetOwnedCount(int arg0) {
    int i = Card_GetIndex(arg0);
    if (i % 2 == 0) {
        return data_02105ae0[i / 2] & 0xf;
    }
    return (data_02105ae0[i / 2] & 0xf0) >> 4;
}
