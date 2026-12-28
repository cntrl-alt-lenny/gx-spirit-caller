#include "../game/ov002_chain.h"

extern void Ov002_RequestDieRoll(int player, int slot);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);

/* targets[0] holds the die roll. */
int Ov002_ResolveBlindDestruction(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        effect->targets[0] = DUEL.replyValues[0];
        Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
        return 0;
    default:
        return 0;
    }
}
