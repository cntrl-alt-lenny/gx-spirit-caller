#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotSetCard(Ov002Effect *unusedEffect, int player, int slot) {
    Ov002Slot *e = DUEL.players[player & 1].slots;

    if (e[slot].card.id == 0) {
        return 0;
    }
    return SLOT(player, slot).faceUp == 0;
}
