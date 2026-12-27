extern char data_ov002_022cf1a4[];
extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_FitsSlotCard7(unsigned short *a, int b, int c) {
    unsigned short *entry = (unsigned short *)(data_ov002_022cf1a4 + (b & 1) * 0x868 + c * 0x14);
    if (*entry != 0) {
        return *a == Ov002_GetSlotCardId(b, c);
    }
    return 0;
}
