#include "../game/ov002_effect_steps.h"
#include "../game/ov002_request.h"

extern char gOv002_Duel_FieldZoneFaceUp[]; /* faceUp of the first player's field zone */

/* If this card's player has a face-up Pandemonium, the other player discards three cards at
 * random. */
int Ov002_ResolveDiscardWithPandemonium(Ov002Effect *effect) {
    int player = effect->player;
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    /* Keep the byte offset for faceUp to match the indexed load. */
    u16 faceUp = *(u16 *)(gOv002_Duel_FieldZoneFaceUp + offset);

    if (faceUp == 0) {
        return 0;
    }
    if (((Ov002Player *)((char *)&DUEL + offset))->slots[FIELD_SLOT].card.id != PANDEMONIUM) {
        return 0;
    }
    Ov002_RequestRandomDiscard(1 - player, 1, 3);
    return 0;
}
