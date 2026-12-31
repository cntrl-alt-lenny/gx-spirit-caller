#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

struct Ov002Effect;
int Ov002_ResolveFiendComedian(Ov002Effect *self, struct Ov002Effect *q) {
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (Ov002_CanActivateEffect(self, q) == 0) {
            return 0;
        }
        if (gOv002_PlayerTypes[self->player] == 1) {
            gOv002_Duel.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(self->player, self->slot, 1, gOv002_Duel.dialogResult);
        return 0x7e;
    case 0x7e:
        Ov002_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        if (gOv002_Duel.replyValues[1] != 0) {
            int side = 1 - self->player;
            int count = gOv002_Duel.players[side & 1].graveCount;
            if (count != 0) {
                Ov002_QueueRemoveFromPlayByGraveCopy(
                        side, &gOv002_Duel.players[side & 1].grave[count - 1], 1);
                return 0x7d;
            }
        } else {
            int side = self->player;
            int other = (1 - side) & 1;
            Ov002_SendDeckTopToGrave(side, gOv002_Duel.players[other].graveCount, 0);
        }
        return 0x7c;
    case 0x7c:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
