#include "../game/ov002_effect_steps.h"

extern int Card_IsToken(int id);

int Ov002_FitsSlotOpposingFaceUpNonTokenTarget(Ov002Effect *effect, int player, int slot) {
    int id = SLOT(player, slot).card.id;

    if (id == 0) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return SLOT(player, slot).faceUp != 0;
}
