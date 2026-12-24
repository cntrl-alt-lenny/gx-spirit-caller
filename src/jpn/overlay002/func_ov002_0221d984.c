typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
extern char data_ov002_022cf08c[];
extern int func_ov002_021b939c(int idx);
extern int func_ov002_021bc538(int a);
extern int func_ov002_021c3304(int a, int b, int c);
extern int func_ov002_021ca1d8(int a);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);

typedef struct {
    u16 f0;
    u16 bit0 : 1;
    u16 pad2 : 15;
    u16 f4;
    u16 lo6 : 8;
    u16 kind : 8;
    u16 f8;
} Card;

int func_ov002_0221d984(Card *c) {
    if (func_ov002_021ca1d8(c->bit0) == 0)
        return 0;
    if (func_ov002_021bc538(c->bit0) == 0)
        return 0;
    if (c->kind == 1) {
        u32 v = func_ov002_021b939c(c->f8);
        u8 b0 = v;
        u8 b1 = (u16)v >> 8;
        u16 hi = v >> 16;
        if (b1 == 0xe) {
            if (func_ov002_021c3304(c->bit0, b0, hi) != 0) {
                func_ov002_0227acc8(c->bit0, (b0 & 1) * 0x868 + data_ov002_022cf08c + 0x418 + (hi << 2), 1, 0);
            }
        }
    }
    return 0;
}
