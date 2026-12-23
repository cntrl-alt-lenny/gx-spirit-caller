extern unsigned int func_0202b83c(int id);
extern int func_ov002_021b9dec(int player, int kind);
extern char data_ov002_022cf0cc[];
extern char data_ov002_022cf0c4[];

int func_ov002_021bc920(int self, int id, int player, int slot)
{
    unsigned int flags = *(unsigned int *)(data_ov002_022cf0cc + (player & 1) * 0x868 + slot * 0x14);
    if (!((flags >> 6) & 1)) {
    if (player == self || *(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + slot * 0x14) != 0) {
    switch (func_ov002_021b9dec(player, slot)) {
    case 0x1521:
    case 0x1798:
    case 0x17e8:
    case 0x17e9:
    case 0x1873:
    case 0x1874:
        return func_0202b83c(id) == func_0202b83c(func_ov002_021b9dec(player, slot));
    }
    }
    }
    return 0;
}


