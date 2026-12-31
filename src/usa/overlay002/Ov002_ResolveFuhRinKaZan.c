#include "game/ov002_effect_cards.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

int Ov002_ResolveFuhRinKaZan(Ov002Effect *self) {
    int mask, side, i;
    int a, b, c, d;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        mask = 0;
        if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyOpposingMonsters)) {
            mask |= 1;
        }
        if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyOpposingSpellTraps)) {
            mask |= 2;
        }
        side = self->player;
        if (gOv002_Duel.players[(1 - side) & 1].handCount) {
            mask |= 4;
        }
        if (gOv002_Duel.players[side & 1].deckCount >= 2) {
            if (gOv002_Duel.phase == 0 ||
                Ov002_CountActiveCardsOf(1 - side, PROTECTOR_OF_THE_SANCTUARY, -1) == 0) {
                mask |= 8;
            }
        }
        if (!mask) {
            return 0;
        }
        if (gOv002_PlayerTypes[self->player] == 1) {
            for (i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    break;
                }
            }
            gOv002_Duel.dialogResult = i;
        } else {
            a = Ov002_GetEffectOptionMessage(self->id, 0);
            b = Ov002_GetEffectOptionMessage(self->id, 1);
            c = Ov002_GetEffectOptionMessage(self->id, 2);
            d = Ov002_GetEffectOptionMessage(self->id, 3);
            Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT, a, b, c, d, mask);
        }
        return 0x7f;
    case 0x7f:
        EFFECTS.targetIndex = gOv002_Duel.dialogResult;
        Ov002_RequestShowSelection(1 - self->player, self->id, gOv002_Duel.dialogResult);
        return 0x7e;
    case 0x7e:
        switch (EFFECTS.targetIndex) {
        case 0:
            Ov002_DestroySlots(self,
                               Ov002_GetSlotMaskWhere(self, Ov002_FitsSlotDestroyOpposingMonsters));
            break;
        case 1:
            Ov002_DestroySlots(
                    self, Ov002_GetSlotMaskWhere(self, Ov002_FitsSlotDestroyOpposingSpellTraps));
            break;
        case 2:
            Ov002_RequestRandomDiscard(1 - self->player, 1, 2);
            break;
        case 3:
            Ov002_QueueEffectDraw(self->player, 2);
            break;
        }
        return 0;
    }
    return 0;
}
