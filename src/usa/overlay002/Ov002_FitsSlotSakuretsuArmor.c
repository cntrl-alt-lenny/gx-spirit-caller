#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* The other player's attacking monster, if the effect can target and affect it. */
int Ov002_FitsSlotSakuretsuArmor(Ov002Effect *effect, int player, int slot) {
    if (player == effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (BATTLE.player != player || BATTLE.slot != slot) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
