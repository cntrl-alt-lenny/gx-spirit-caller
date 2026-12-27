#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInHand(unsigned int bit, unsigned int field9);
extern void func_ov002_021d792c(unsigned int bit, int);

int Ov002_StartDiscardSelfFromHand(Ov002Effect *effect) {
    int n = Ov002_FindInHand(effect->player, effect->copy);

    if (n >= 0) {
        func_ov002_021d792c(effect->player, n);
    }
    return 1;
}
