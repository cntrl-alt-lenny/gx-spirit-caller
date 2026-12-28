#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

int Ov002_FitsSlotMindHaxorz(Ov002Effect *effect, int player, int slot) {
    Ov002CardWord *card;

    card = &gOv002_Duel.players[player & 1].slots[slot].card;
    if (card->id == 0) {
        return 0;
    }
    if (effect->player == player) {
        return 0;
    }
    return gOv002_Duel.players[player & 1].slots[slot].faceUp == 0;
}
