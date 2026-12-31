#include "../game/ov002_battle.h"
#include "../game/ov002_turn_view.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_turn.h"

/* targets[1] of the effect keeps which of the two choices was made. */
int Ov002_ChooseShift(Ov002Effect *self, Ov002Effect *other) {
    int a, b;
    switch (gOv002_Chain.choiceState) {
    case 0:
        a = Ov002_CanActivateRedirectAttackOrEffect(self, other) == 2;
        b = self->event == 0x12 && gOv002_Battle.player != self->player &&
            gOv002_Battle.other == self->player && Ov002_CountFittingSlots(self) != 0;
        if (a && b) {
            gOv002_Chain.choiceState = 10;
            return 0;
        }
        if (a) {
            self->targets[1] = 1;
        } else {
            self->targets[1] = 2;
        }
        break;
    case 10:
        if (gOv002_PlayerTypes[self->player] == 1) {
            data_ov002_022d008c.dialogResult = 2;
        } else {
            Ov002_AskYesNo(0x109);
        }
        gOv002_Chain.choiceState++;
        return 0;
    case 11:
        self->targets[1] = data_ov002_022d008c.dialogResult + 1;
        gOv002_Chain.choiceState = 0;
        break;
    }
    switch (self->targets[1]) {
    case 1:
        return Ov002_ChooseReplacementEffectTarget(self, other);
    case 2:
        return Ov002_ChooseFieldTarget(self, other);
    }
    return 1;
}
