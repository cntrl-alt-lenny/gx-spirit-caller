#include "../game/ov002_chain_state.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_effects.h"

struct Obj {
    u16 id;
    u16 side:1, rest:15;
    u16 pad:2, skip:1, rest4:13;
};

int Ov002_ResolveLightforceSword(struct Obj *p) {
    Ov002CardWord *node;
    unsigned char kind;
    if (p->skip) return 0;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (gOv002_Duel.players[(1 - p->side) & 1].handCount == 0) return 0;
        Ov002_RequestRandomHandChoice(1 - p->side, 0);
        return 0x7f;
    case 0x7f:
        node = Ov002_GetCardWord(1 - p->side, HAND, gOv002_Duel.replyValues[0]);
        kind = (gOv002_Duel.turnPlayer == p->side) + 6;
        Ov002_AddPlayerEffect((1 - p->side), p->id, (u16)((kind << 4) | 1), (u16)(node->index * 2 + node->player));
        Ov002_QueueRemoveFromPlayByHandCopy(1 - p->side, node, 0x81);
        return 0;
    }
    return 0;
}
