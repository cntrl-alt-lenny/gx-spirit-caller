typedef struct { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned count:8; unsigned rest:2; } Card;
typedef struct { Card card; unsigned pad; unsigned short value; char pad2[6]; unsigned flags; } Slot;
typedef struct { char pad[0x30]; Slot slots[5]; char tail[0x7d4]; } Bank;
extern Bank data_ov002_022cf16c[];
extern int func_ov002_021bb068(int id);
extern int func_ov002_021b9ecc(int player, int idx);
extern int func_0202e328(int unused0);
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);
int func_ov002_02263a1c(int self) {
    int k;
    if (func_ov002_021bb068(0x150e)) return 1;
    for (k = 0; k < 2; k++) {
        int player = self ^ k;
        int i;
        int id;
        char *row = (char *)&data_ov002_022cf16c[player & 1];
        for (i = 0; i <= 4; i++, row += 0x14) {
            id = func_ov002_021b9ecc(player, i);
            if (func_0202e328(id)) {
                unsigned flags = *(unsigned *)(row + 0x40);
                if (((flags >> 16) & 1) || ((flags >> 17) & 1) || ((flags >> 19) & 1)) {
                    unsigned value = *(unsigned short *)(row + 0x38);
                    value &= ~((flags >> 6) & 1);
                    if (value & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                        unsigned packed = ((unsigned)(player << 31) & 0x80000000) | 0xa200000 | ((i << 16) & 0x1f0000) | (unsigned short)id;
                        func_ov002_021e30b4(packed, (unsigned short)(data_ov002_022cf16c[player & 1].slots[i].card.count * 2 + data_ov002_022cf16c[player & 1].slots[i].card.flag), 0);
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
