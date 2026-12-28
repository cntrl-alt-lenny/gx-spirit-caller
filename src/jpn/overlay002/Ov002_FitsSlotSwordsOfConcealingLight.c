#include "../game/ov002_effect_steps.h"

/* An opposing monster that is not already face down in defence position. */
int Ov002_FitsSlotSwordsOfConcealingLight(Ov002Effect *effect, int player, int slot) {
    u32 id = SLOT(player, slot).card.id;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (player != 1 - effect->player) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        if (SLOT(player, slot).battlePosition != 0) {
            return 0;
        }
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return 1;
}
