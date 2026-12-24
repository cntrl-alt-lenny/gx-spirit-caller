typedef struct {
    unsigned short w0;
    unsigned short bit0:1, pad1:13, bit14:1, pad15:1;
} S021ff3bc;
struct Card { unsigned int id:13, rest:19; };
extern char data_ov002_022ce1a8[];
extern int data_ov002_022cd65c[];
extern int func_0202ea5c(int unused0);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int player, int phase, int card, int arg);
extern int *func_ov002_021afa94(void);
extern void func_ov002_021b0b24(int self, int arg1);
extern int func_ov002_021bc5e4(int arg0);
extern int func_ov002_021e26d0(int self_thing, int arg1);
extern int func_ov002_021e277c(int arg0);
/* The original passes only the object to this callee with an unused second parameter. */
extern int func_ov002_021ff2cc();
extern int func_ov002_0223f5dc(S021ff3bc *self);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02211a74(S021ff3bc *self, int arg1) {
    int player = self->bit0 ^ self->bit14;
    int flag;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (func_ov002_021ff2cc(self, arg1) == 0) return 0;
        if (self->w0 == 0x17f5) {
            if (func_ov002_0223f5dc(self) == 0) return 0;
        }
        if (func_ov002_022535a4(player, self->w0, func_ov002_0223f5dc(self)) == 0) {
            func_ov002_021ae320(player, 0x122);
            return 0x78;
        }
        func_ov002_021ae320(player, 0x11d);
        return 0x7f;
    case 0x7f:
        func_ov002_021af8f0(player, 6, self->w0, func_ov002_0223f5dc(self));
        return 0x7e;
    case 0x7e:
        flag = 0;
        switch (self->w0) {
        case 0x10e4:
            if ((((struct Card *)func_ov002_021afa94())->id) == 0xfe5) flag = 1;
            break;
        case 0x1529: case 0x1642: case 0x165a: case 0x167d:
        case 0x17af: case 0x17c9: case 0x17d3: case 0x17da:
        case 0x1814: case 0x1817: case 0x187e: case 0x18a3:
        case 0x1907: case 0x195c: case 0x19b1: case 0x19b5: case 0x19d8:
            flag = 1;
            break;
        }
        if (player == data_ov002_022cd65c[1]) {
            if (func_0202ea5c(((struct Card *)func_ov002_021afa94())->id) != 0)
                func_ov002_021b0b24(0x32, 1);
        }
        *(int *)(data_ov002_022ce1a8 + 0x5ac) = func_ov002_021bc5e4(player);
        func_ov002_0227acc8(player, func_ov002_021afa94(), 1,
            (unsigned short)flag | (self->w0 << 16));
        return 0x7d;
    case 0x7d:
        func_ov002_021e277c(player);
        return 1;
    case 0x78:
        func_ov002_021e26d0(player, 1);
        return 0x77;
    case 0x77:
        func_ov002_0226af64(1-player);
        return 0x76;
    case 0x76:
        func_ov002_021e26d0(player, 0);
        return 0x75;
    case 0x75:
        func_ov002_021e277c(player);
        return 0;
    }
    return 0;
}


