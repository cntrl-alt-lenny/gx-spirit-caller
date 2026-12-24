#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Self022286ec {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short rest : 15;
    char _pad4[16];
    int f14;
};

extern int func_0202e1e0(int x);
extern int func_ov002_021b939c(int arg0);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);

int func_ov002_022285fc(struct Self022286ec *self) {
    int callResult;
    unsigned int byte1;
    unsigned int byte0;
    unsigned int high16;

    if (func_ov002_021ff2cc((struct Ov002Self *)self) == 0) {
        return 0;
    }
    callResult = func_ov002_021b939c(self->f14);
    byte1 = ((unsigned short)callResult >> 8) & 0xff;
    byte0 = callResult & 0xff;
    high16 = (unsigned short)((unsigned int)callResult >> 16);

    if (byte1 == 0xe) {
        if (func_0202e1e0(data_ov002_022cf08c.records[self->f14].id) != 0) {
            if (func_ov002_021c3304(self->b0, byte0, high16) != 0) {
                Ov002Player *rowBase = &data_ov002_022cf08c.players[byte0 & 1];
                Ov002CardWord *arr = rowBase->grave;
                func_ov002_0227acc8(self->b0, &arr[high16], 1, (int)self->f0 << 16);
            }
        }
    }
    return 0;
}
