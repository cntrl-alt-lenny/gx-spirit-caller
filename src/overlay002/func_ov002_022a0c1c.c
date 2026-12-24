#include <nitro/g2.h>

typedef unsigned int u32;

typedef struct { int pad0[9]; int count; int pad1[2]; int row; } Self;
typedef struct { int pad0[2]; int a; int b; } Data;

extern Data gTextState;
extern void *func_ov002_021afbd4(int i);
extern void func_ov002_0229cfa0(char *buf, void *obj);
extern int func_020aaddc(char *buf);
extern void Text_InitArea(Data *d, int a, int b);
extern int DialogText_Get(void *obj);
extern void func_02005188(Data *d, int a, int b, int c, int e, int f);

int func_ov002_022a0c1c(Self *self)
{
    char buf[0x100];
    void *best = 0;
    int bestLen = 0;
    int i;
    int base;

    for (i = 0; i < self->count; i++) {
        void *obj = func_ov002_021afbd4(i);
        if (obj) {
            int len;
            func_ov002_0229cfa0(buf, obj);
            len = func_020aaddc(buf);
            if (bestLen < len) {
                bestLen = len;
                best = obj;
            }
        }
    }

    base = G2S_GetBG2CharPtr() + (((self->row << 5) + 1) << 6);
    Text_InitArea(&gTextState, 0x18, 0x12);
    func_02005188(&gTextState, DialogText_Get(best), base, 0, 4, 0xc);
    return (int)((u32)(((gTextState.a != 0) ? 1 : 0) * 0xc + gTextState.b + 7) >> 3) - 1;
}
