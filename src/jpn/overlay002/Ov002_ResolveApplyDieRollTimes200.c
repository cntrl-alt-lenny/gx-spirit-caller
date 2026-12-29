#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_request.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

int Ov002_ResolveApplyDieRollTimes200(Ov002Effect *arg)
{
    Ov002Slot *s;
    int p = arg->player;
    int idx = arg->slot;

    s = &gOv002_Duel.players[p & 1].slots[idx];

    if (arg->copy != s->card.index * 2 + s->card.player) {
        return 0;
    }
    if (gOv002_Duel.players[p & 1].slots[idx].active == 0) {
        return 0;
    }
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        Ov002_RequestDieRoll(p, idx);
        return 0x7f;
    case 0x7f:
        Ov002_QueueAddSlotEffect(p, idx, arg->id, 3, (u16)(gOv002_Duel.replyValues[0] * 200));
        return 0;
    default:
        return 0;
    }
}
