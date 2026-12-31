#include "../game/ov002_player_fields.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveReviveSelfAndReturnHandCards(Ov002Effect *self, Ov002Effect *arg) {
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0) {
            return 0;
        }
        Ov002_ResolveReviveSelf(self, arg);
        if (self->player != self->valueBit11 && self->player == self->eventPlayer) {
            if (gOv002_HandCounts[(1 - self->player) & 1].value >= 2) {
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov002_BeginEventGroup();
        Ov002_RequestCardPrompt(1 - self->player, self->id);
        return 0x7e;
    case 0x7c:
    case 0x7e:
        if (gOv002_HandCounts[(1 - self->player) & 1].value != 0) {
            Ov002_RequestChooseHandCard(1 - self->player, self->id);
        }
        return gOv002_Chain.resolveResult - 1;
    case 0x7b:
    case 0x7d:
        if (gOv002_HandCounts[(1 - self->player) & 1].value != 0) {
            Ov002_QueueMoveCopyHandToDeck(1 - self->player, gOv002_DuelRequestAndReply.reply[0], 0);
        }
        return gOv002_Chain.resolveResult - 1;
    case 0x7a:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
