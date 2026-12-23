struct Arg { unsigned short id; unsigned short side:1; unsigned short pad:13; unsigned short other:1; unsigned short top:1; };
struct Global { char pad[0x5a8]; int state; };
struct Mode { char pad[0xd44]; int value; };
struct Record { unsigned int card:13; unsigned int bit:1; unsigned int pad:8; unsigned int value:8; unsigned int top:2; };
extern struct Global data_ov002_022ce1a8;
extern struct Mode data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3dc(int self, int idx);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021ca360(int arg0, int arg1);
/* The original supplies only r0 and r1 to this four-parameter thunk. */
extern int func_ov002_021d8198();
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_021ff2cc(struct Arg *p, int unused1);
extern int func_ov002_0223f5dc(struct Arg *p);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_022368d0(struct Arg *p, int unused) {
    int side = p->side ^ p->other;
    struct Record *r;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_022535a4(side, p->id, func_ov002_0223f5dc(p)) == 0) {
            func_ov002_021ae320(side, 0x15);
            return 0x78;
        } else {
            func_ov002_021ae320(side, 0x5e);
            return 0x7e;
        }
    case 0x7e:
        func_ov002_021af8f0(side, 6, p->id, func_ov002_0223f5dc(p));
        return 0x7d;
    case 0x7d:
        if (func_ov002_021ff2cc(p, unused) != 0 && func_ov002_021ca360(side, ((struct Record *)func_ov002_021afa94())->card) != 0) {
            if (data_ov002_022cd664[side] == 1) {
                data_ov002_022d008c.value = ((struct Record *)func_ov002_021afa94())->card == 0x18aa;
            } else {
                r = (struct Record *)func_ov002_021afa94();
                func_ov002_021ae3dc(0x35, ((struct Record *)func_ov002_021afa94())->value * 2 + r->bit);
            }
            return 0x7c;
        } else {
            data_ov002_022d008c.value = 0;
            return 0x7c;
        }
    case 0x7c:
        if (data_ov002_022d008c.value != 0) {
            func_ov002_0227acc8(side, func_ov002_021afa94(), 1, (unsigned int)p->id << 16);
        } else {
            func_ov002_021d8198(side, (int)func_ov002_021afa94());
        }
        return 0x64;
    case 0x78:
        func_ov002_0226af64(1 - side);
        return 0x64;
    case 0x64:
        func_ov002_021e277c(side);
        return 0;
    }
    return 0;
}

