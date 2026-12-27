#include "../game/ov002_ai.h"

int Ov002_AiHasNoOwnFaceUpFieldSpell(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002Player *row = &DUEL.players[effect->player & 1];
    int faceUp = 0;

    if (row->slots[FIELD_SLOT].card.id != 0) {
        if (DUEL.players[effect->player & 1].slots[FIELD_SLOT].faceUp != 0) {
            faceUp = 1;
        }
    }
    return faceUp == 0;
}
