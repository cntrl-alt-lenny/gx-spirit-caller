#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_prompt.h"

#include "../game/ov002_chain.h"

int Ov002_ChoosePlayerFieldTarget(Ov002Effect *self, Ov002Effect *context) {
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlots(self) == 0) {
            return 1;
        }
        Ov002_ShowFieldTargetPrompt(self, context);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectFitsSlot);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            return 1;
        }
        EFFECTS.choiceState--;
        return 0;
    }
    return 1;
}
