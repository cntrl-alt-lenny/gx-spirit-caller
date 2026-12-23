struct Card { unsigned short id; unsigned short side : 1; unsigned short rest : 15; };
struct State { char pad[0x5a8]; int mode; };
struct Packed { unsigned int low : 13; unsigned int flag : 1; unsigned int middle : 8; unsigned int index : 8; unsigned int high : 2; };
extern struct State data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern void func_ov002_021e1780(int arg0, int idx, int arg2);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_02244efc(int a, int b);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
int func_ov002_0221fd0c(struct Card *c) {
    struct Packed *p;
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        if (func_ov002_022535a4(c->side, c->id, 0) == 0) {
            func_ov002_021ae320(c->side, 0xd);
            return 0x7e;
        } else {
            func_ov002_021af8f0(c->side, 6, c->id, 0);
            return 0x7f;
        }
    case 0x7f:
        p = (struct Packed *)func_ov002_021afa94();
        func_ov002_021e1780(c->side, ((struct Packed *)func_ov002_021afa94())->index * 2 + p->flag, 0);
        return 0x7d;
    case 0x7e:
        func_ov002_0226af64(1 - c->side);
        return 0x7d;
    case 0x7d:
        func_ov002_021e277c(c->side);
        func_ov002_02244efc(0x24, 0);
        return 0;
    }
    return 0;
}
