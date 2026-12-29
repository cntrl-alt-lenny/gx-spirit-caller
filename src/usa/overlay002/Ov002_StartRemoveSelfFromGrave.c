#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue_moves.h"

int Ov002_StartRemoveSelfFromGrave(Ov002Effect *effect) {
    int idx;
    char *ptr;

    idx = Ov002_FindInGrave(effect->player, effect->copy);
    ptr = ((char *)&DUEL) + (effect->player & 1) * (int)sizeof(Ov002Player) + 0x18 + 0x400 + idx *
            4;
    Ov002_QueueRemoveFromPlayByGraveCopy(effect->player, ptr, 0);
    return 1;
}
