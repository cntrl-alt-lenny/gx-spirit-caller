#include "../game/ov002_chain.h"

extern int Ov002_CanSlotGoToGrave(int player, int index); /* may the card go to the grave? */
extern int Card_HasSameName(int first, int second);

/* The player's Field Spell is face up, can be sent to the grave and counts as Umi. */
int Ov002_CanActivateSendFaceUpUmi(Ov002Effect *effect) {
    if (DUEL.players[effect->player & 1].slots[FIELD_SLOT].faceUp == 0) {
        return 0;
    }
    if (Ov002_CanSlotGoToGrave(effect->player, FIELD_SLOT) == 0) {
        return 0;
    }
    return Card_HasSameName(DUEL.players[effect->player & 1].slots[FIELD_SLOT].card.id, UMI);
}
