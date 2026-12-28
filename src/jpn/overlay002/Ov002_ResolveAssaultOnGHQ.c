#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);

int Ov002_ResolveAssaultOnGHQ(Ov002Effect *effect) {
    if (CE288->f_5a8 == 0x7f)
        goto case_7f;
    if (CE288->f_5a8 != 0x80)
        goto default_case;
    return Ov002_TryDestroyFirstTarget(effect) != 0 ? 0x7f : 0;
case_7f:
    Ov002_SendDeckTopToGrave(1 - effect->player, 2, 1);
    return 0;
default_case:
    return 0;
}
