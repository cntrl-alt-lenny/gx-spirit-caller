typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 n0 : 8;
    u16 n : 8;
} Arg;

typedef struct {
    u32 v : 13;
} Ent;

extern char data_ov002_022cf08c[];

extern int func_ov002_0223de48(Arg *, int, int *);
extern int func_ov002_021c1fa4(Arg *, int, int, int);
extern int func_ov002_021de80c(Arg *, int, int);

int func_ov002_02233414(Arg *arg)
{
    int i;
    int mask = 0;
    i = mask;
    int v;
    int lo, hi;

    for (; i < arg->n; i++) {
        if (func_ov002_0223de48(arg, i, &v) == 0) {
            continue;
        }
        lo = v & 0xff;
        hi = (((u16)v) >> 8) & 0xff;
        if (((Ent *)(data_ov002_022cf08c + (lo & 1) * 0x868 + hi * 0x14 + 0x30))->v == 0) {
            continue;
        }
        if (func_ov002_021c1fa4(arg, lo, hi, 1) != 0) {
            mask |= 1 << (hi + (lo << 4));
        }
    }
    func_ov002_021de80c(arg, mask, 2);
    return 0;
}
