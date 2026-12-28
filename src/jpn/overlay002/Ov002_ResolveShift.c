#include "../game/ov002_effect.h"

extern struct { char _pad[0xd0]; unsigned int f_d0; } data_ov002_022d008c;
extern int Ov002_ResolveRedirectEffectTarget(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_ResolveRedirectAttackToStoredTarget(Ov002Effect *effect,
        Ov002Effect *unusedPrevious);

int Ov002_ResolveShift(Ov002Effect *a, Ov002Effect *b) {
    unsigned int v;
    if (a->effectNegated) {
        return 0;
    }
    switch (a->targets[1]) {
    case 1:
        return Ov002_ResolveRedirectEffectTarget(a, b);
    case 2:
        v = data_ov002_022d008c.f_d0;
        if (v & 1) {
            return 0;
        }
        if (((v >> 1) & 1) == 0) {
            return 0;
        }
        return Ov002_ResolveRedirectAttackToStoredTarget(a, b);
    default:
        return 0;
    }
}
