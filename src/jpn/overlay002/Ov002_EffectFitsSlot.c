#include "../game/ov002_duel.h"

typedef struct { char pad[0x5c0]; int f; } Glob;

extern Glob data_ov002_022ce1a8;
extern int *func_ov002_0225737c(int a);

int Ov002_EffectFitsSlot(int a0, int a1, int a2) {
    int *p = func_ov002_0225737c(a0);
    if (p != 0 && p[2] != 0) {
        data_ov002_022ce1a8.f = 0;
        if (((data_ov002_022cf08c.players[a1 & 1].slots[a2].flags >> 2) & 1) == 0) {
            return ((int (*)(int, int, int))p[2])(a0, a1, a2);
        }
        return 0;
    }
    return 1;
}
