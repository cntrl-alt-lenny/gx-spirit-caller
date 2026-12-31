#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveChooseEffectByGraveCount(Ov002Effect *self, Ov002Effect *unused) {
    if (self->event == 6) {
        int count = Ov002_CountInGraveByExactId(self->player, self->id);
        switch (gOv002_Chain.resolveResult) {
        case 128: {
            int player = self->player;
            int idx = self->slot;
            int field = self->copy;
            Ov002CardWord *key = &gOv002_Duel.players[player & 1].slots[idx].card;
            if (field != key->index * 2 + key->player) {
                return 0;
            }
            if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
                return 0;
            }
            if (count == 0) {
                return 0;
            }
            gOv002_Chain.resolveValue = 0;
            gOv002_Chain.resolveValue2 = 0;
            return 127;
        }
        case 127:
            if (gOv002_PlayerTypes[self->player] == 1) {
                int i;
                for (i = 0; i < 3; i++) {
                    if (!(gOv002_Chain.resolveValue2 & (1 << i))) {
                        gOv002_Duel.dialogResult = i;
                        return 126;
                    }
                }
            } else {
                int a = Ov002_GetEffectOptionMessage(self->id, 0);
                int b = Ov002_GetEffectOptionMessage(self->id, 1);
                int c = Ov002_GetEffectOptionMessage(self->id, 2);
                Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT, a, b, c, 0,
                                         ~gOv002_Chain.resolveValue2);
            }
            return 126;
        case 126:
            self->targets[2] = gOv002_Duel.dialogResult;
            Ov002_RequestShowSelection(1 - self->player, self->id, gOv002_Duel.dialogResult);
            return 125;
        case 125:
            gOv002_Chain.resolveValue2 |= 1 << self->targets[2];
            if (count > 3) {
                count = 3;
            }
            gOv002_Chain.resolveValue++;
            if (gOv002_Chain.resolveValue < count) {
                return 127;
            }
            Ov002_QueueSetSlotCounter(self->player, self->slot, gOv002_Chain.resolveValue2);
            return 0;
        }
    } else if (self->event == 15) {
        return Ov002_ResolveGrantSelfExtraAttack(self);
    } else if (self->event == 22) {
        return Ov002_ResolveLifePointChanges(self, unused);
    }
    return 0;
}
