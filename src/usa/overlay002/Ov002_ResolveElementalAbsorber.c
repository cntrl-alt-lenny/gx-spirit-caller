#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/card_data.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

typedef struct { unsigned short id; unsigned short bit : 1; unsigned short row : 5; } Self;

int Ov002_ResolveElementalAbsorber(Self *self) {
    int i;
    int attr;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (Ov002_CountMonstersInHand(self->bit) == 0) {
            Ov002_QueueSetHandOpen(self->bit, 1);
            return 0x78;
        }
        Ov002_RequestChooseHandCard(self->bit, self->id);
        return 0x7f;
    case 0x7f:
        i = gOv002_Duel.replyValues[0];
        attr = Card_GetAttribute(gOv002_Duel.players[self->bit & 1].hand[i].id);
        Ov002_QueueRemoveFromPlayByHandCopy(self->bit, &gOv002_Duel.players[self->bit & 1].hand[i], 0);
        Ov002_QueueSetSlotCounter(self->bit, self->row, attr);
        return 0;
    case 0x78:
        Ov002_RequestCardPrompt(1 - self->bit, self->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(self->bit, 0);
        return 0;
    }
    return 0;
}
