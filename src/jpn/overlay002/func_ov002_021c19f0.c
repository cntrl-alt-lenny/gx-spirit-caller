extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern int func_ov002_021b9dec(int, int);
extern int func_ov002_021b3160(int, int, int, int);
extern int func_ov002_021b8f20(int, int);
extern int func_ov002_021bad9c(int, int, int);
extern int func_ov002_021baf88(int);
extern int func_ov002_021bd5e8(int);

int func_ov002_021c19f0(int self, int idx) {
    int id = func_ov002_021b9dec(self, idx);
    int result = 0;
    int off;
    int slot;
    char *p;
    if (id == 0) return 0;
    if (idx >= 5) return 0;
    if (*(int *)(data_ov002_022ce1a8 + 0x5c4) != 0) return 0;
    off = (self & 1) * 0x868;
    slot = idx * 20;
    if (*(unsigned short *)(data_ov002_022cf0c4 + off + slot) == 0) return 0;
    p = data_ov002_022cf0cc + off;
    if (((*(unsigned int *)(p + slot) >> 6) & 1) == 0) {
        unsigned int flags = *(unsigned int *)(slot + (unsigned int)p);
        if ((((flags >> 1) | (flags >> 2)) & 1) == 0) {
        switch (id) {
        case 0x12a8:
        case 0x13cd:
        case 0x1706:
        case 0x1709:
            if (func_ov002_021bd5e8(0x10f4) != 0) {
                if (((*(unsigned int *)(p + slot) >> 6) & 1) == 0) return 3;
            }
            break;
        case 0x164e:
        case 0x1742:
        case 0x17d1:
        case 0x17d3:
            return 3;
        case 0x1814:
        case 0x181a:
            result |= 2;
            break;
        }
    }
    }
    if (func_ov002_021b3160(self, idx, 0x1693, self) != 0) result |= 2;
    if (func_ov002_021b3160(self, idx, 0x1693, 1-self) != 0) result |= 1;
    if (func_ov002_021b8f20(self, idx) == 0) {
        if (func_ov002_021baf88(0x1667) != 0) return 3;
        if (func_ov002_021bad9c(self, 0x17a1, -1) != 0) result |= 2;
        if (func_ov002_021bad9c(1-self, 0x17a1, -1) != 0) result |= 1;
    }
    return result;
}






