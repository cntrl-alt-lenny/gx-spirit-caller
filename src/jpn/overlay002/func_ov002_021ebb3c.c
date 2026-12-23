typedef struct {
    unsigned short id;
    unsigned short player : 1;
    unsigned short pad : 5;
    unsigned short kind : 6;
    unsigned short rest : 4;
} Self;
extern char data_ov002_022cf0c4[];
extern int func_0202e810(int id);
extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021ba024(int a, int b, int c);
extern int func_ov002_021bc1a8(int a, int b);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc7e8(int a, int b, int c);
int func_ov002_021ebb3c(Self *self, int player, int idx) {
    if (self->kind == 0x23) return 1;
    if (func_ov002_021bc7e8(self->player, player, idx) == 0) return 0;
    int off = idx * 0x14;
    int poff = (player & 1) * 0x868;
    char *row = data_ov002_022cf0c4 + poff;
    if (*(unsigned short *)(off + row) == 0) return 0;
    if (func_ov002_021bc538(self->player) == 0) {
        if (self->player != player) return 0;
        if (func_ov002_021bc1a8(player, idx) == 0) return 0;
    }
    switch (self->id) {
    case 0x12c5: return func_ov002_021ba024(player, idx, 0xfe0);
    case 0x167d: return func_ov002_021ba024(player, idx, 0xfc9);
    case 0x1768: return func_0202e810(func_ov002_021b9dec(player, idx));
    default: return 1;
    }
}


