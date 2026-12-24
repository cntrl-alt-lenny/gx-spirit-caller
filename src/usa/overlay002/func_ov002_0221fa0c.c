struct Card { unsigned short id; unsigned short side : 1; unsigned short rest : 15; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021e26d0(int self_thing, int arg1);
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_0221fa0c(struct Card *self) {
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        if (func_ov002_021bc538(self->side) == 0) return 0;
        if (func_ov002_021ca1d8(self->side) == 0) return 0;
        if (func_ov002_022535a4(self->side, self->id, 0) == 0) {
            func_ov002_021ae320(self->side, 0xd);
            return 0x6e;
        } else {
            func_ov002_021ae320(self->side, 0x11d);
            return 0x7f;
        }
    case 0x7f:
        func_ov002_021af8f0(self->side, 6, self->id, 0);
        return 0x7e;
    case 0x7e:
        func_ov002_0227acc8(self->side, func_ov002_021afa94(), 1, 0);
        return 0x64;
    case 0x6e:
        func_ov002_021e26d0(self->side, 1);
        return 0x6d;
    case 0x6d:
        func_ov002_0226af64(1 - self->side);
        return 0x6c;
    case 0x6c:
        func_ov002_021e26d0(self->side, 0);
        return 0x64;
    case 0x64:
        func_ov002_021e277c(self->side);
        return 0;
    }
    return 0;
}

