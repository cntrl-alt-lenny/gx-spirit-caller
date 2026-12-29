#include "../game/ov002_duel.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"

int Ov002_ChoosePyramidEnergy(Ov002Effect *self) {
    switch (EFFECTS.choiceState) {
    case 0:
        if (gOv002_PlayerTypes[self->player] == 1) {
            int side = BATTLE.other;
            if (side == self->player) {
                gOv002_Duel.dialogResult = 0;
            } else {
                gOv002_Duel.dialogResult =
                        gOv002_Duel.players[side & 1].slots[BATTLE.otherSlot].value;
            }
        } else {
            Ov002_AskFromFourOptions(0x7f, 0x198, 0x199, 0, 0, 15);
        }
        EFFECTS.choiceState++;
        return 0;
    case 1:
        Ov002_AppendEffectChoice(self, (u16)(gOv002_Duel.dialogResult + 1));
        Ov002_RequestShowSelection(1 - self->player, self->id, gOv002_Duel.dialogResult);
        return 1;
    }
    return 0;
}
