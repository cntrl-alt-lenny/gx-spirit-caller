#include "../game/ov002_ai.h"

int Ov002_AiCanReplaceDifferentFieldSpell(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int found;

    if (DUEL.fieldSpell != effect->id) {
        found = 0;
        if (DUEL.players[effect->player & 1].slots[FIELD_SLOT].card.id != 0 &&
                DUEL.players[effect->player & 1].slots[FIELD_SLOT].faceUp != 0) {
            found = 1;
        }
        return found == 0;
    }
    return 0;
}
