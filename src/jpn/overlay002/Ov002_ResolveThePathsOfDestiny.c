#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"

int Ov002_ResolveThePathsOfDestiny(Ov002Effect *card) {
    int side = gOv002_Duel.turnPlayer ^ gOv002_Chain.resolveValue;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        gOv002_Chain.resolveValue = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(side, side == card->player ? card->slot : -1, 1, 1);
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.replyValues[1] != 0) {
            Ov002_QueueGainLifePoints(side, 2000);
        } else {
            Ov002_DealEffectDamage(card, side, 2000);
        }
        return 0x7d;
    case 0x7d:
        if (++gOv002_Chain.resolveValue < 2) {
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
