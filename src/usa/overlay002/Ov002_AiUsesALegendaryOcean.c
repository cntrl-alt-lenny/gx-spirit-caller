#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

int Ov002_AiUsesALegendaryOcean(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002Player *row = &DUEL.players[effect->player & 1];

    if (row->slots[FIELD_SLOT].card.id == UMI) {
        return 1;
    }
    return Ov002_AiHasNoOwnFaceUpFieldSpell(effect, previous);
}
