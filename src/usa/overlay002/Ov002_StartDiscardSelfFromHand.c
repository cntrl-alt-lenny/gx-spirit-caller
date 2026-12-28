#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInHand(int player, u32 copy);
extern void Ov002_DiscardHandCardAsCost(int player, int handIndex);

/* The cost is discarding this card from the hand. */
int Ov002_StartDiscardSelfFromHand(Ov002Effect *effect) {
    int handIndex = Ov002_FindInHand(effect->player, effect->copy);

    if (handIndex >= 0) {
        Ov002_DiscardHandCardAsCost(effect->player, handIndex);
    }
    return 1;
}
