#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"

int Ov002_ResolveSixthSense(Ov002Effect *self) {
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (gOv002_PlayerTypes[self->player] == 1) {
            gOv002_Duel.dialogResult = 0x60;
        } else {
            Ov002_AskForDieFaces(0x128, 2);
        }
        return 0x7f;
    case 0x7f:
        gOv002_Chain.resolveFlags = gOv002_Duel.dialogResult;
        Ov002_RequestCardPromptWithValue(1-self->player, self->id, gOv002_Duel.dialogResult);
        return 0x7e;
    case 0x7e:
        Ov002_RequestDieRoll(1-self->player, -1);
        return 0x7d;
    case 0x7d: {
        int index = gOv002_Duel.replyValues[0];
        unsigned int flags = gOv002_Chain.resolveFlags;
        if (flags & (1 << index)) {
            Ov002_QueueEffectDraw(self->player, index);
        } else {
            Ov002_SendDeckTopToGrave(self->player, index, 0);
        }
        return 0;
    }
    default: return 0;
    }
}
