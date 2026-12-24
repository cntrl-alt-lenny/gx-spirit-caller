struct Card {
    unsigned short id;
    unsigned short player : 1;
    unsigned short rest : 15;
};
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_0223f5dc(struct Card *a);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);

int func_ov002_0221d198(struct Card *a) {
    int v;
    int *p;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021ca1d8(a->player) == 0) return 0;
        if (func_ov002_021bc538(a->player) == 0) return 0;
        if (a->id == 0x140b || a->id == 0x1a98) {
            if (func_ov002_0223f5dc(a) == 0) return 0;
        }
        v = func_ov002_0223f5dc(a);
        if (func_ov002_022535a4(a->player, a->id, v) == 0) {
            func_ov002_021ae320(a->player, 0xd);
            return 0x6e;
        } else {
            func_ov002_021ae320(a->player, 0x30);
            return 0x7f;
        }
    case 0x7f:
        v = func_ov002_0223f5dc(a);
        func_ov002_021af8f0(a->player, 6, a->id, v);
        return 0x7e;
    case 0x7e:
        p = func_ov002_021afa94();
        func_ov002_0227acc8(a->player, p, 1, a->id << 16);
        return 0x64;
    case 0x6e:
        func_ov002_0226af64(1 - a->player);
        return 0x64;
    case 0x64:
        func_ov002_021e277c(a->player);
        return 0;
    }
    return 0;
}
