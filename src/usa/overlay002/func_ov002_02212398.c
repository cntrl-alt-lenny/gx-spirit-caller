typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 rest:15; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_0223f5dc(struct Self *self);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern int func_ov002_0227ab74(int a, int b, int c, int d, int e);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02212398(struct Self *self) {
    switch(data_ov002_022ce1a8.mode) {
    case 0x80:
        if (func_ov002_021ca1d8(self->player) == 0) return 0;
        if (func_ov002_021bc538(self->player) == 0) return 0;
        if (func_ov002_022535a4(self->player, self->id, func_ov002_0223f5dc(self)) == 0) return 0;
        func_ov002_021ae320(self->player, 0x1a);
        return 0x7f;
    case 0x7f:
        func_ov002_021af8f0(self->player, 6, self->id, func_ov002_0223f5dc(self));
        return 0x7e;
    case 0x7e:
        if (self->id == 0x114a) {
            func_ov002_0227ab74(self->player, (int)func_ov002_021afa94(), 1, 0, 0);
        } else {
            func_ov002_0227acc8(self->player, func_ov002_021afa94(), 1, 0);
        }
        return 0;
    }
    return 0;
}

