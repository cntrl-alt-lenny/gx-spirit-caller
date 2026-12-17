extern char data_ov002_022ce288[];
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1ac[];
extern int func_ov002_021b9ecc(int player, int idx);

int func_ov002_021c1d4c(int self, int idx) {
    int id = func_ov002_021b9ecc(self, idx);
    if (id == 0) return 0;
    if (idx >= 5) return 0;
    if (*(int *)(data_ov002_022ce288 + 0x5c4) != 0) return 0;
    if (*(unsigned short *)(data_ov002_022cf1a4 + (self & 1) * 0x868 + idx * 20) == 0) return 0;
    if (((*(unsigned int *)(data_ov002_022cf1ac + (self & 1) * 0x868 + idx * 20) >> 6) & 1) == 0) {
        if ((((*(unsigned int *)(data_ov002_022cf1ac + (self & 1) * 0x868 + idx * 20) >> 1) |
              (*(unsigned int *)(data_ov002_022cf1ac + (self & 1) * 0x868 + idx * 20) >> 2)) & 1) == 0) {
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
