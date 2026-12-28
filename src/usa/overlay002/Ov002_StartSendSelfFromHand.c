#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInHand(u32 player, u32 copy);
extern void Ov002_SendHandCardAsCost(int player, int handIndex);

/* The cost is sending this card from the hand to the Graveyard. */
int Ov002_StartSendSelfFromHand(Ov002Effect *effect) {
    int handIndex = Ov002_FindInHand(effect->player, effect->copy);

    if (handIndex >= 0) {
        Ov002_SendHandCardAsCost(effect->player, handIndex);
    }
    return 1;
}
