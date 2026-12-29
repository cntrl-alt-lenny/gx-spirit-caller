#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_prompt.h"

int Ov002_ChooseOptionalListTarget(Ov002Effect *self, Ov002Effect *b) {
    if (Ov002_CanActivateWithListableCard(self, b) == 0) {
        return 1;
    }
    if (self->targets[2] == 0) {
        switch (gOv002_Chain.choiceState) {
        case 0:
            if (gOv002_PlayerTypes[self->player] == 1) {
                gOv002_Duel.dialogResult = 1;
            } else {
                Ov002_AskYesNo(0x2f);
            }
            gOv002_Chain.choiceState++;
            return 0;
        case 1:
            if (gOv002_Duel.dialogResult == 0) {
                return 1;
            }
            gOv002_Chain.choiceState = 0;
            self->targets[2] = 1;
            return 0;
        }
    }
    return Ov002_ChooseListTarget(self, b);
}
