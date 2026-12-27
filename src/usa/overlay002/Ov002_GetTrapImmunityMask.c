extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_GetTrapImmunityMask(int self, int idx) {
    int id = Ov002_GetSlotCardId(self, idx);
    if (id == 0) return 0;
    if (idx >= 5) return 0;
    if (*(int *)(data_ov002_022ce1a8 + 0x5c4) != 0) return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + (self & 1) * 0x868 + idx * 20) == 0) return 0;
    if (((*(unsigned int *)(data_ov002_022cf0cc + (self & 1) * 0x868 + idx * 20) >> 6) & 1) == 0) {
        if ((((*(unsigned int *)(data_ov002_022cf0cc + (self & 1) * 0x868 + idx * 20) >> 1) |
              (*(unsigned int *)(data_ov002_022cf0cc + (self & 1) * 0x868 + idx * 20) >> 2)) & 1) == 0) {
            switch (id) {
            case 0x1437:
            case 0x194e:
            case 0x19c3:
                return 3;
            }
        }
    }
    return 0;
}
