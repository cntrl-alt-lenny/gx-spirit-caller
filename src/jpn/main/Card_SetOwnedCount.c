extern unsigned short Card_GetIndex(int id);
extern unsigned char data_02105ae0[];

void Card_SetOwnedCount(int id, int value) {
    int i = Card_GetIndex(id);
    if (i % 2 == 0) {
        data_02105ae0[i / 2] &= 0xf0;
        data_02105ae0[i / 2] |= value;
    } else {
        data_02105ae0[i / 2] = (data_02105ae0[i / 2] & 0xf) | (value << 4);
    }
}
