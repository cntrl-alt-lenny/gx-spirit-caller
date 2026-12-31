#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_resolve_moves.h"

/* Negates the previous link and requests the destruction of its card where that card is now: on
 * the field, in the hand or in the Deck. */
int Ov002_ResolveNegateAndDestroyAcrossAreas(Ov002Effect *effect, Ov002Effect *previous) {
    unsigned int packed;
    int kind;

    if (!previous) {
        return 0;
    }
    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;
    packed = Ov002_FindCard(previous->copy);
    Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
    kind = ((u16)packed >> 8) & 0xff;
    if ((unsigned int)kind <= FIELD_SLOT) {
        if ((u16)(packed >> 16)) {
            Ov002_QueueDestroyCardInBattleBuffer(effect,
                    gOv002_Battle.other == previous->player && gOv002_Battle.otherSlot == previous->slot);
        } else {
            Ov002_DestroySlot(effect, previous->player, previous->slot);
        }
    } else if (kind == HAND) {
        int side = previous->player;
        int index = (u16)(packed >> 16);
        Ov002Player *row = &gOv002_Duel.players[side & 1];
        Ov002_DestroyHandCard(side, (u16)index, &row->hand[(u16)index], side != effect->player);
    } else if (kind == DECK) {
        int side = packed & 0xff;
        Ov002_DestroyDeckCard(side, (u16)(packed >> 16), side != effect->player);
        Ov002_QueueDeckShuffle(side);
    }
    return 0;
}
