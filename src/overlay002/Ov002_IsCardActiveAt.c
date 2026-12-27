extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1ac[];
extern char data_ov002_022d016c[];
extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_IsCardActiveAt(int player, int slot, int id) {
    int r = 0;
    int ok = 0;
    if (id == Ov002_GetSlotCardId(player, slot)) {
        int off = (player & 1) * 0x868;
        unsigned short h = *(unsigned short *)(data_ov002_022cf1a4 + off + slot * 20);
        unsigned int f = *(unsigned int *)(data_ov002_022cf1ac + off + slot * 20);
        if ((h & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
            ok = 1;
        }
    }
    if (ok) {
        if (!(*(unsigned int *)(data_ov002_022d016c + 0xd4) & (1 << (slot + player * 16)))) {
            r = 1;
        }
    }
    return r;
}
