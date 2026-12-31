#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_request.h"

int Ov002_ResolveSendHandCardsBySideFlags(Ov002Effect *self) {
    int side = gOv002_Duel.turnPlayer ^ gOv002_Chain.resolveValue;
    int active = (unsigned char)(self->value >> (side * 8)) != 0;
    Ov002CardWord *slot = &gOv002_Duel.players[self->player & 1].slots[self->slot].card;
    if (self->copy != slot->index * 2 + slot->player) {
        return 0;
    }
    if (gOv002_Duel.players[self->player & 1].slots[self->slot].active == 0) {
        return 0;
    }
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        gOv002_Chain.resolveValue = 0;
    case 0x7f:
        if (active && gOv002_Duel.players[side & 1].handCount) {
            Ov002_RequestSendHandToGrave(side, active, 0, 0);
        }
        return 0x7e;
    case 0x7e:
        ++gOv002_Chain.resolveValue;
        return gOv002_Chain.resolveValue < 2 ? 0x7f : 0;
    default: return 0;
    }
}
