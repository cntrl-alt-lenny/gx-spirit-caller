#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);

int Ov002_CanActivateRemoveTwoFromGraveOnce(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) >= 2;
}
