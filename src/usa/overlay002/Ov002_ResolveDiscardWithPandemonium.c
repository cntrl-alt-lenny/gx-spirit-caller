#include "../game/ov002_effect_steps.h"
#include "../game/ov002_request.h"

/* If this card's player has a face-up Pandemonium, the other player discards three cards at
 * random. */
int Ov002_ResolveDiscardWithPandemonium(Ov002Effect *effect) {
    int player = effect->player;

    if (SLOT(player, FIELD_SLOT).faceUp == 0) {
        return 0;
    }
    if (SLOT(player, FIELD_SLOT).card.id != PANDEMONIUM) {
        return 0;
    }
    Ov002_RequestRandomDiscard(1 - player, 1, 3);
    return 0;
}
