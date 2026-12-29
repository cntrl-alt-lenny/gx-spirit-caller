#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"

struct Obj { u16 pad; u16 player:1; u16 :15; };

int Ov002_ResolveBothDrawThenDiscard(struct Obj *self) {
    int player = gOv002_Duel.turnPlayer ^ gOv002_Chain.resolveValue;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        Ov002_DrawCards(self->player, 1);
        Ov002_DrawCards(1 - self->player, 1);
        return 0x7f;
    case 0x7f:
        gOv002_Chain.resolveValue = 0;
        Ov002_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        Ov002_RequestDiscard(player, 1, 0, player != self->player);
        return 0x7d;
    case 0x7d:
        if (++gOv002_Chain.resolveValue < 2) return 0x7e;
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
