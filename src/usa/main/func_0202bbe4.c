extern unsigned short func_0202b060(int id);
extern unsigned char data_02105dd8[];

void func_0202bbe4(int id, int bit, int enabled) {
    int index = func_0202b060(id);
    unsigned int mask = 1U << bit;
    if (enabled) {
        data_02105dd8[index] |= mask;
    } else {
        data_02105dd8[index] &= ~mask;
    }
}
