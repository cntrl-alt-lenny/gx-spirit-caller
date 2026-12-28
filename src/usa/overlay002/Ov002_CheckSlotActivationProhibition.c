#include "../game/ov002_effect.h"

typedef struct P {
    u32 a : 13;
    u32 b : 1;
    u32 pad : 8;
    u32 c : 8;
    u32 pad2 : 2;
} P;

extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_IsActivationProhibited(Ov002Effect *effect);

int Ov002_CheckSlotActivationProhibition(int a, int n, int arg2) {
    P *p;
    Ov002Effect effect;
    u16 ta, tn;
    int *z;
    if (n <= 4) {
        return 0;
    }
    p = Ov002_GetCardWord(a, n, arg2);
    ta = a;
    tn = n;
    z = (int *)&effect;
    z[0] = 0;
    effect.player = ta;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    z[4] = 0;
    z[5] = 0;
    effect.slot = n;
    effect.id = p->a;
    effect.copy = p->b + (p->c << 1);
    effect.category = 0;
    Ov002_IsActivationProhibited(&effect);
}
