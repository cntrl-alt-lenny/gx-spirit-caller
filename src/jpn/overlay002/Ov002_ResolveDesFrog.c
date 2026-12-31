#include "game/card_ids.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveDesFrog(Ov002Effect *self, Ov002Effect *arg) {
    int side = self->player ^ self->swapPlayer;
    int n;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0) {
            return 0;
        }
        n = Ov002_CountInGraveByExactId(side, T_A_D_P_O_L_E);
        gOv002_Chain.resolveValue = n;
        if (n >= Ov002_CountFreeMonsterZonesFor(self, side)) {
            n = Ov002_CountFreeMonsterZonesFor(self, side);
        }
        gOv002_Chain.resolveValue = n;
        if (n == 0) {
            return 0;
        }
        if (Ov002_ListCards(side, self->id, Ov002_GetCardListArgument(self)) == 0) {
            Ov002_ShowPrompt(side, MSG_NO_SUMMON);
            return 0x78;
        }
        Ov002_ShowPrompt(side, MSG_SUMMON_MONSTERS);
        return 0x7f;
    case 0x7f:
        n = gOv002_Chain.resolveValue;
        if (n >= 0x20) {
            n = 0x20;
        }
        Ov002_OpenCardList(side, n + LIST_ADJUSTED_BASE, self->id, Ov002_GetCardListArgument(self));
        return 0x7e;
    case 0x7e:
        Ov002_BeginEventGroup();
        self->targets[0] = gOv002_Duel.dialogResult;
        gOv002_Chain.resolveValue = 0;
        return 0x7d;
    case 0x7d:
        if (gOv002_Chain.resolveValue < self->targets[0]) {
            Ov002_StartSpecialSummonAskPosition(side,
                    Ov002_GetListCardByOrder(gOv002_Chain.resolveValue + 1), 1, self->id << 16);
            gOv002_Chain.resolveValue++;
            return 0x7d;
        }
        Ov002_EndEventGroup();
        return 0x64;
    case 0x78:
        Ov002_QueueSetHandOpen(side, 1);
        return 0x77;
    case 0x77:
        Ov002_RequestShowOtherDeck(1 - side);
        return 0x76;
    case 0x76:
        Ov002_QueueSetHandOpen(side, 0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(side);
        return 0;
    }
    return 0;
}
