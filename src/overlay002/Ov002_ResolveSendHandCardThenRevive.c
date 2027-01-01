#include "game/card_ids.h"
#include "game/ov002_chain_state.h"
#include "game/ov002_areas.h"
#include "game/ov002_duel.h"
#include "game/ov002_request.h"
#include "game/ov002_resolve_summon.h"
#include "game/ov002_slot_effects.h"

/* Sends one card from the hand to the Graveyard, if a copy is there that Parasite Paracide does not
 * mark, then revives the target. */
int Ov002_ResolveSendHandCardThenRevive(Ov002Effect *self, Ov002Effect *arg) {
    Ov002CardWord *card;
    u32 i;

    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        i = 0;
        if (i < gOv002_Duel.players[self->player & 1].handCount) {
            do {
                card = &gOv002_Duel.players[(u32)self->player & 1].hand[i];
                if (Ov002_SlotHasEffectValue(self->player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                        card->index * 2 +
                        card->player) == 0) {
                    Ov002_RequestSendHandToGrave(self->player, 1, 0, 0);
                    return 0x7f;
                }
                i++;
            } while (i < gOv002_Duel.players[self->player & 1].handCount);
        }
        return 0;
    case 0x7f:
        return Ov002_ResolveReviveGraveTarget(self, arg);
    default:
        return 0;
    }
}
