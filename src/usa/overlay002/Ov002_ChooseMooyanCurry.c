#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"

#include "../game/ov002_chain.h"

int Ov002_ChooseMooyanCurry(Ov002Effect *self) {
    switch (gOv002_Chain.choiceState) {
    case 0: {
        int player = self->player;
        if (gOv002_PlayerTypes[player] == 1) {
            gOv002_Duel.dialogResult = 0;
        } else {
            Ov002_AskFromFourOptions(0x67, 0x196, 0x197, 0, 0, 0xf);
        }
        gOv002_Chain.choiceState++;
        return 0;
    }
    case 1: {
        Ov002_AppendEffectChoice(self, (u16)(self->player ^ gOv002_Duel.dialogResult));
        Ov002_RequestShowSelection(1 - self->player, self->id, gOv002_Duel.dialogResult);
        gOv002_Chain.choiceState++;
        return 0;
    }
    default:
        return 1;
    }
}
