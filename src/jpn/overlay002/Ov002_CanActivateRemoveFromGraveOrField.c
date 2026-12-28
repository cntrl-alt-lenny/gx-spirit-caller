#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountMonsters(int player);

int Ov002_CanActivateRemoveFromGraveOrField(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, 0x14a0) != 0) {
        return Ov002_CountMonsters(effect->player) > 1 ? 1 : 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) > 0 ? 1 : 0;
}
