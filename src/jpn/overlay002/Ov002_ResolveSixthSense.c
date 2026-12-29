#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"

struct Arg { u16 id; u16 side:1; u16 rest:15; };

int Ov002_ResolveSixthSense(struct Arg *self) {
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (gOv002_PlayerTypes[self->side] == 1) {
            gOv002_Duel.dialogResult = 0x60;
        } else {
            Ov002_AskForDieFaces(0x128, 2);
        }
        return 0x7f;
    case 0x7f:
        gOv002_Chain.resolveFlags = gOv002_Duel.dialogResult;
        Ov002_RequestCardPromptWithValue(1-self->side, self->id, gOv002_Duel.dialogResult);
        return 0x7e;
    case 0x7e:
        Ov002_RequestDieRoll(1-self->side, -1);
        return 0x7d;
    case 0x7d: {
        int index = gOv002_Duel.replyValues[0];
        unsigned int flags = gOv002_Chain.resolveFlags;
        if (flags & (1 << index)) {
            Ov002_DrawCards(self->side, index);
        } else {
            Ov002_SendDeckTopToGrave(self->side, index, 0);
        }
        return 0;
    }
    default: return 0;
    }
}
