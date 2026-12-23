typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
struct Slot { unsigned int id : 13; char pad[16]; };
struct Board { char pad[0x30]; struct Slot slots[5]; char tail[0x7d4]; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c2[];
extern char data_ov002_022d008c[];
extern int func_ov002_021c1d64(Card021c1e44 *, int, int);
extern int func_ov002_021c8400(int player, int slot);
extern int func_ov002_021b8f20(int, int);
extern int func_ov002_021b9dec(int, int);
extern int func_0202ea74(int);
int func_ov002_021e9d68(Card021c1e44 *self, int player, int idx) {
    int slot;
    int side;

    if (idx >= 5) return 0;
    slot = idx * 20;
    side = (player & 1) * 0x868;
    if (((struct Board *)data_ov002_022cf08c)[player & 1].slots[idx].id == 0) return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + side + slot) == 0) return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
    switch (self->f0) {
    case 0x12cb:
    case 0x16e1:
        return 1;
    case 0x15df:
        return *(unsigned short *)((char *)self + 0xc) == func_ov002_021c8400(player, idx);
    case 0x17b6:
        return player == *(int *)(data_ov002_022d008c + 0xcec);
    case 0x17b3:
        if (*(unsigned short *)(data_ov002_022cf0c2 + side + slot) != 0) return 0;
        return func_ov002_021b8f20(player, idx);
    case 0x1840:
        return func_ov002_021b9dec(player, idx) == 0xfe5;
    case 0x1988:
        if (func_0202ea74(func_ov002_021b9dec(player, idx)) && func_ov002_021b9dec(player, idx) != 0x18a7) return 1;
        return 0;
    }
    return 0;
}















