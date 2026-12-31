#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_core.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"

int Ov002_StartMystikWok(Ov002Effect *self) {
    Ov002CardStats stats;
    switch (gOv002_Chain.startState) {
    case 0:
        Ov002_RequestTributeChoice(self->player, 65535, 0);
        gOv002_Chain.startState++;
        return 0;
    case 1:
        Ov002_ComputeCardStats((unsigned char)gOv002_Duel.replyValues[0],
                               (unsigned char)(gOv002_Duel.replyValues[0] >> 8), &stats);
        self->targets[0] = stats.attack > 65535 ? 65535 : stats.attack;
        self->targets[1] = stats.defense > 65535 ? 65535 : stats.defense;
        if (gOv002_PlayerTypes[self->player] == 1) {
            gOv002_Duel.dialogResult = self->targets[0] < self->targets[1] ? 1 : 0;
        } else {
            Ov002_AskFromFourOptions(129, 408, 409, 0, 0, 15);
        }
        gOv002_Chain.startState++;
        return 0;
    case 2:
        Ov002_TributeOwnSlot((unsigned char)gOv002_Duel.replyValues[0],
                             (unsigned char)(gOv002_Duel.replyValues[0] >> 8));
        gOv002_Chain.startState++;
        return 0;
    case 3:
        switch (gOv002_Duel.dialogResult) {
        case 0:
            self->targets[2] = self->targets[0];
            break;
        case 1:
            self->targets[2] = self->targets[1];
            break;
        }
        Ov002_RequestShowSelection(1 - self->player, self->id, gOv002_Duel.dialogResult);
        gOv002_Chain.startState++;
        return 0;
    default:
        return 1;
    }
}
