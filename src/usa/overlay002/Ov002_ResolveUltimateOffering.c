#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveUltimateOffering(Ov002Effect *self) {
    unsigned side;
    unsigned key;
    if (self->effectNegated) {
        return 0;
    }
    side = self->player;
    key = self->copy;
    if (key != gOv002_Duel.players[side & 1].slots[self->slot].card.index * 2 +
                       gOv002_Duel.players[side & 1].slots[self->slot].card.player) {
        return 0;
    }
    if (gOv002_Duel.flags & 1) {
        return 0;
    }
    if (self->targets[2] == 0) {
        return 0;
    }
    switch (gOv002_Chain.resolveResult) {
    case 0x80: {
        unsigned i, count = 0;
        unsigned limit = gOv002_Duel.players[side & 1].handCount;
        for (i = 0; i < limit; i++) {
            if (Ov002_GetNormalSummonOrSetMask(
                        self->player,
                        gOv002_Duel.players[self->player & 1].hand[i].index * 2 +
                                gOv002_Duel.players[self->player & 1].hand[i].player)) {
                count++;
            }
            limit = gOv002_Duel.players[self->player & 1].handCount;
        }
        if (count == 0) {
            return 0x78;
        }
        Ov002_ShowPrompt(self->player, 0x27);
        return 0x7f;
    }
    case 0x7f:
        gOv002_Selection.option = 0;
        side = self->player;
        if (gOv002_PlayerTypes[side] == 1) {
            Ov002_AiChooseHandSummonOrSet(side);
        } else {
            Ov002_StartLocalSelection(6);
        }
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.selectionDone == 0) {
            return 0x80;
        }
        if (gOv002_Duel.selectedAction != 4 && gOv002_Duel.selectedAction != 6) {
            return 0x7f;
        }
        Ov002_StartSelectedSummon(gOv002_Duel.selectedAction == 4 ? 1 : 0, 0, 0);
        return 0x7d;
    case 0x7d:
        if (gOv002_Selection.flag3) {
            return 0x7f;
        }
        Ov002_QueueAddPlayerEffect(side, self->id, 1, 0);
        return 0;
    case 0x78:
        Ov002_QueueSetHandOpen(side, 1);
        Ov002_RequestCardPrompt(1 - self->player, self->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(side, 0);
        return 0;
    }
    return 0;
}
