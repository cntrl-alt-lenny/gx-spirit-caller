#include "../game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 n0 : 8;
    u16 n : 8;
} Arg;

extern int Ov002_IsTargetStillThere(Arg *self, int idx, int *out);
extern int func_ov002_021c1fa4(Arg *card, int side, int slot, int check);
extern int Ov002_RemoveSlotsFromPlay(Arg *, int, int);

int Ov002_ResolveDDTrapHole(Arg *arg)
{
    int i;
    int mask = 0;
    i = mask;
    int v;
    int lo, hi;

    for (; i < arg->n; i++) {
        if (Ov002_IsTargetStillThere(arg, i, &v) == 0) {
            continue;
        }
        lo = v & 0xff;
        hi = (((u16)v) >> 8) & 0xff;
        if (data_ov002_022cf08c.players[lo & 1].slots[hi].card.id == 0) {
            continue;
        }
        if (func_ov002_021c1fa4(arg, lo, hi, 1) != 0) {
            mask |= 1 << (hi + (lo << 4));
        }
    }
    Ov002_RemoveSlotsFromPlay(arg, mask, 2);
    return 0;
}
