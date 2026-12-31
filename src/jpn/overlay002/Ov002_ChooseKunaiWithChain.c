#include "../game/ov002_battle.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_turn.h"

/* targets[2] of the effect keeps the chosen option. */

int Ov002_ChooseKunaiWithChain(Ov002Effect *self) {
    int available, other, side, slot;
    switch (gOv002_Chain.choiceState) {
    case 0:
        available = Ov002_CountFittingSlots(self) > 0;
        other = 0;
        if ((u16)(self->event + 0xffee) <= 1) {
            side = gOv002_Battle.player;
            slot = gOv002_Battle.slot;
            if (gOv002_Duel.players[side & 1].slots[slot].card.id != 0 &&
                gOv002_Duel.players[side & 1].slots[slot].value == 0 &&
                Ov002_CanTargetSlot(self, side, slot) != 0) {
                if (self->player != side) {
                    other = 1;
                }
            }
        }
        if (available && other) {
            if (gOv002_PlayerTypes[self->player] == 1) {
                gOv002_Duel.dialogResult = 2;
            } else {
                Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT, 0x1a0, 0x1a1, 0x1a2, 0, 0xf);
            }
        } else if (other) {
            gOv002_Duel.dialogResult = 0;
        } else if (available) {
            gOv002_Duel.dialogResult = 1;
        }
        gOv002_Chain.choiceState++;
        return 0;
    case 1:
        self->targets[2] = gOv002_Duel.dialogResult + 1;
        if (gOv002_Duel.dialogResult != 1) {
            Ov002_AddTarget(self, gOv002_Battle.player, gOv002_Battle.slot);
        }
        if (gOv002_Duel.dialogResult == 0) {
            return 1;
        }
        gOv002_Chain.choiceState++;
        return 0;
    case 2:
        if (gOv002_PlayerTypes[self->player] == 1) {
            slot = Ov002_AiPickEquipTarget(self,self->player,-1,1);
            Ov002_AddTarget(self,self->player,slot);
            return 1;
        }
        Ov002_ShowPrompt(self->player,0x79);
        Ov002_StartSlotSelection(self->player,self->id,(int)Ov002_EffectFitsSlot);
        gOv002_Chain.choiceState++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self,gOv002_Duel.selectedPlayer,gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            return 1;
        }
        gOv002_Chain.choiceState--;
        return 0;
    }
    return 0;
}
