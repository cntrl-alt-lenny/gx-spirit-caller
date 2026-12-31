#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartTypeZeroMagicCrusher(Ov002Effect *self, Ov002Effect *arg) {
    switch (gOv002_Chain.startState) {
    case 0:
        if (self->category == 3) {
            gOv002_Duel.dialogResult = 1;
        } else if (Ov002_CanActivateDiscardSpellOrPlay(self, arg) == 2) {
            if (gOv002_PlayerTypes[self->player] == 1) {
                gOv002_Duel.dialogResult = 0;
            } else {
                Ov002_AskYesNo(0x10e);
            }
        } else {
            gOv002_Duel.dialogResult = 0;
        }
        gOv002_Chain.startState++;
        return 0;
    case 1:
        self->discardChoice = gOv002_Duel.dialogResult;
        if (gOv002_Duel.dialogResult == 0) {
            return 1;
        }
        Ov002_RequestDiscardAsCost(self->player, 1, 0, 1);
        return 1;
    }
    return 0;
}
