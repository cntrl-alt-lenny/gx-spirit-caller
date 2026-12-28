#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_RequestCardPrompt(int player, int effectId);

int Ov002_StartOptionalSummonFromHand(Ov002Effect *effect, Ov002Effect *previous) {
    int side = effect->player ^ effect->swapPlayer;
    unsigned int i;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return -1;
    }
    i = 0;
    if (i < DUEL.players[side & 1].handCount) {
        do {
            if (Ov002_CountListableCards(side, effect->id, i) != 0) {
                return Ov002_StartOptionalActivation(effect, previous);
            }
            i++;
        } while (i < DUEL.players[side & 1].handCount);
    }
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(side, MSG_NO_SUMMON);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_RequestCardPrompt(1 - side, EFFECT_KEY_DECLINED);
        return -1;
    }
    return -1;
}
