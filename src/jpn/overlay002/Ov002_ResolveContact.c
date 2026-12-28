#include "../game/ov002_chain.h"

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_SendSlotsToGrave(Ov002Effect *effect, int mask);
extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveContact(Ov002Effect *effect, Ov002Effect *previous) {
    int result;

    if (EFFECTS.resolveResult == 0x80) {
        if (Ov002_CanSpecialSummon(effect->player) == 0)
            return 0;
        if (Ov002_SendSlotsToGrave(effect, Ov002_GetFittingSlotsInCurrentMode(effect)) != 0)
            return 0x7f;
        return 0;
    }
    EFFECTS.resolveResult++;
    result = Ov002_ResolveSummonNamedListChoice(effect, previous);
    if (result != 0)
        return result - 1;
    return 0;
}
