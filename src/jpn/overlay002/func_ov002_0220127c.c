typedef unsigned short u16;

typedef struct {
    u16 pad0;
    u16 flag : 1;
} Arg;

typedef struct {
    char pad0[0x14];
    int a;
    char pad1[0x864];
    int b;
} Data;

extern Data data_ov002_022cf08c;
extern int func_ov002_021ca5b8(int, int);

int func_ov002_0220127c(Arg *p) {
    if (func_ov002_021ca5b8(p->flag, 0) && data_ov002_022cf08c.a) {
        return 1;
    }
    if (func_ov002_021ca5b8(p->flag, 1) && data_ov002_022cf08c.b) {
        return 1;
    }
    return 0;
}
