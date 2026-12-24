typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
struct Self {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
    unsigned short w4;
    unsigned short low6 : 8;
    unsigned short count : 8;
    unsigned short ids[1];
};
struct State { char pad[0x5a8]; int state; int index; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern int func_ov002_021ff2cc(S021ff3bc *p, int unused1);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021b98d4(int player, int id);
extern int func_ov002_021c3304(int player, int owner, int slot);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02220f60(struct Self *self, int unused1) {
    int slot;
    int result;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        result = func_ov002_021ff2cc((S021ff3bc *)self, unused1);
        if (result == 0) return 0;
        func_ov002_021e2a4c(result);
        data_ov002_022ce1a8.index = 0;
        return 0x7f;
    case 0x7f:
        if (data_ov002_022ce1a8.index < self->count && func_ov002_021bc538(self->bit0) != 0) {
            slot = func_ov002_021b98d4(self->bit0, self->ids[data_ov002_022ce1a8.index]);
            if (slot >= 0 && func_ov002_021c3304(self->bit0, self->bit0, slot) != 0) {
                func_ov002_0227acc8(self->bit0, data_ov002_022cf08c + (self->bit0 & 1) * 0x868 + 0x418 + slot * 4, 1, self->w0 << 16);
            }
            data_ov002_022ce1a8.index++;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        func_ov002_021e2b6c((int)self);
        return 0;
    default:
        return 0;
    }
}
