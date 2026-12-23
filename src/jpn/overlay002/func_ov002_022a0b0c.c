typedef unsigned int u32;

typedef struct { int pad0[9]; int count; int pad1[2]; int row; } Self;
typedef struct { int pad0[2]; int a; int b; } Data;

extern Data data_02102bb0;
extern void *func_ov002_021afaf4(int i);
extern void func_ov002_0229ce90(char *buf, void *obj);
extern int func_020aace8(char *buf);
extern int func_0208dd64(void);
extern void func_02001cec(Data *d, int a, int b);
extern int func_0202b778(void *obj);
extern void func_0200516c(Data *d, int a, int b, int c, int e, int f);

int func_ov002_022a0b0c(Self *self)
{
    char buf[0x100];
    void *best = 0;
    int bestLen = 0;
    int i;
    int base;

    for (i = 0; i < self->count; i++) {
        void *obj = func_ov002_021afaf4(i);
        if (obj) {
            int len;
            func_ov002_0229ce90(buf, obj);
            len = func_020aace8(buf);
            if (bestLen < len) {
                bestLen = len;
                best = obj;
            }
        }
    }

    base = func_0208dd64() + (((self->row << 5) + 1) << 6);
    func_02001cec(&data_02102bb0, 0x18, 0x12);
    func_0200516c(&data_02102bb0, func_0202b778(best), base, 0, 4, 0xc);
    return (int)((u32)(((data_02102bb0.a != 0) ? 1 : 0) * 0xc + data_02102bb0.b + 7) >> 3) - 1;
}
