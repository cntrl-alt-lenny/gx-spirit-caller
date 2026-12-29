#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/card_data.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

int Ov002_ResolveElementalAbsorber(Ov002Effect *self) {
    int i;
    int attr;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (Ov002_CountMonstersInHand(self->player) == 0) {
            Ov002_QueueSetHandOpen(self->player, 1);
            return 0x78;
        }
        Ov002_RequestChooseHandCard(self->player, self->id);
        return 0x7f;
    case 0x7f:
        i = gOv002_Duel.replyValues[0];
        attr = Card_GetAttribute(gOv002_Duel.players[self->player & 1].hand[i].id);
        Ov002_QueueRemoveFromPlayByHandCopy(self->player, &gOv002_Duel.players[self->player & 1].hand[i], 0);
        Ov002_QueueSetSlotCounter(self->player, self->slot, attr);
        return 0;
    case 0x78:
        Ov002_RequestCardPrompt(1 - self->player, self->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(self->player, 0);
        return 0;
    }
    return 0;
}
