extern unsigned short Card_GetIndex(int id);
extern unsigned char data_02105eb8[];

void Card_SetMark(int id, int bit, int enabled) {
    int index = Card_GetIndex(id);
    unsigned int mask = 1U << bit;
    if (enabled) {
        data_02105eb8[index] |= mask;
    } else {
        data_02105eb8[index] &= ~mask;
    }
}
