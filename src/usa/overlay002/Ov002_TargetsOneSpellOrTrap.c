#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTrapMonster(int player, int slot);

int Ov002_TargetsOneSpellOrTrap(Ov002Effect *effect) {
    u32 v = Ov002_GetTargetSlot(effect, 0);
    u16 t = v;
    u32 lo = v & 0xff;
    int hi = (t >> 8) & 0xff;
    if (effect->targetCount != 1) {
        return 0;
    }
    if (hi >= 5 && hi <= 10) {
        return 1;
    }
    if (hi < 5 && Ov002_IsTrapMonster(lo, hi) != 0) {
        return 1;
    }
    return 0;
}
