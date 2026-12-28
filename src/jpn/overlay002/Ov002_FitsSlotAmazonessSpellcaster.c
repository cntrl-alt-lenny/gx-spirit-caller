#include "../game/ov002_effect_steps.h"

extern int Card_IsAmazoness(int id);

/* A face-up monster; on the player's own side it must be an Amazoness. */
int Ov002_FitsSlotAmazonessSpellcaster(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (player != effect->player) {
        return 1;
    }
    return Card_IsAmazoness(Ov002_GetSlotCardId(player, slot));
}
