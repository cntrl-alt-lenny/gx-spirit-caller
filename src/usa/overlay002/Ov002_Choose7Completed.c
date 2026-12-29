#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_request.h"
#include "../game/ov002_target_slot.h"

#include "../game/ov002_effect_steps.h"

int Ov002_Choose7Completed(Ov002Effect *self, Ov002Effect *previous) {
    if (gOv002_PlayerTypes[self->player] == 1) {
        Ov002_AiChooseEffectTarget(self, previous, EFFECT_KEY_EQUIP_TARGET);
        Ov002_AppendEffectChoice(self, 1);
        return 1;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_ShowPrompt(self->player, MSG_EQUIP_TARGET);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_FitsSlotEquipTarget);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        }
        EFFECTS.choiceState--;
        return 0;
    case 2:
        Ov002_AskFromFourOptions(0x7f, 0x198, 0x199, 0, 0, 0xf);
        EFFECTS.choiceState++;
        return 0;
    case 3:
        Ov002_AppendEffectChoice(self, (u16)(gOv002_Duel.dialogResult + 1));
        Ov002_RequestShowSelection(1 - self->player, self->id, gOv002_Duel.dialogResult);
        return 1;
    }
    return 0;
}
