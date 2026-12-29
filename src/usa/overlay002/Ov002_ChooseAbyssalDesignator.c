#include "game/ov002_extra_cards.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_request.h"

int Ov002_ChooseAbyssalDesignator(Ov002Effect *self) {
    switch (gOv002_Chain.choiceState) {
    case 0:
        Ov002_RequestAttribute(self->player, self->id, 1, 0xff);
        gOv002_Chain.choiceState++;
        return 0;
    case 1:
        Ov002_AppendEffectChoice(self, gOv002_Duel.replyValues[1]);
        Ov002_RequestCardPromptWithValue(1 - self->player, DNA_TRANSPLANT,
                gOv002_Duel.replyValues[1]);
        gOv002_Chain.choiceState++;
        return 0;
    case 2:
        Ov002_RequestMonsterType(self->player, self->id);
        gOv002_Chain.choiceState++;
        return 0;
    case 3:
        Ov002_AppendEffectChoice(self, gOv002_Duel.replyValues[0]);
        Ov002_RequestCardPromptWithValue(1 - self->player, DNA_SURGERY, gOv002_Duel.replyValues[0]);
        gOv002_Chain.choiceState++;
        return 0;
    }
    return 1;
}
