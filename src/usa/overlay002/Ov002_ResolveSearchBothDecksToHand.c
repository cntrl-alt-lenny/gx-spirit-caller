#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

int Ov002_ResolveSearchBothDecksToHand(Ov002Effect *self) {
    int state = gOv002_Chain.resolveResult;
    int side = gOv002_Duel.turnPlayer ^ gOv002_Chain.resolveValue;
    switch (state) {
    case 0x80:
        gOv002_Chain.resolveValue = 0;
        self->targets[0] = 0;
        self->targets[1] = 0;
        return 0x7f;
    case 0x7f:
        if (Ov002_ListCards(side, self->id, 0) == 0) {
            return 0x79;
        }
        Ov002_RequestCardListChoice(side, self->id, 0);
        return 0x7e;
    case 0x7e:
        self->targets[side] = gOv002_Duel.replyValues[1];
        return 0x78;
    case 0x79:
        Ov002_RequestShowOtherDeck(1 - side);
        return 0x78;
    case 0x78:
        if (++gOv002_Chain.resolveValue < 2) {
            return 0x7f;
        }
        gOv002_Chain.resolveValue = 0;
        return 0x77;
    case 0x77:
        if (self->targets[side] != 0) {
            Ov002_AddDeckCardToHand(side, Ov002_GetCardWordByCopy(self->targets[side]));
        }
        return ++gOv002_Chain.resolveValue < 2 ? 0x77 : 0x6e;
    case 0x6e:
        Ov002_QueueDeckShuffle(gOv002_Duel.turnPlayer);
        Ov002_QueueDeckShuffle(1 - gOv002_Duel.turnPlayer);
        return 0;
    default:
        return 0;
    }
}
