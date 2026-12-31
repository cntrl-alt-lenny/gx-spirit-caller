#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveLightforceSword(Ov002Effect *p) {
    Ov002CardWord *node;
    unsigned char kind;
    if (p->effectNegated) {
        return 0;
    }
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (gOv002_Duel.players[(1 - p->player) & 1].handCount == 0) {
            return 0;
        }
        Ov002_RequestRandomHandIndexOrRemoval(1 - p->player, 0);
        return 0x7f;
    case 0x7f:
        node = Ov002_GetCardWord(1 - p->player, HAND, gOv002_Duel.replyValues[0]);
        kind = (gOv002_Duel.turnPlayer == p->player) + 6;
        Ov002_QueueAddPlayerEffect((1 - p->player), p->id, (u16)((kind << 4) | 1), (u16)(node->index * 2 + node->player));
        Ov002_QueueRemoveFromPlayByHandCopy(1 - p->player, node, 0x81);
        return 0;
    }
    return 0;
}
