#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(unsigned player, unsigned copy);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);

int Ov002_StartRemoveSelfFromGrave(Ov002Effect *effect) {
    int idx;
    char *ptr;

    idx = Ov002_FindInGrave(effect->player, effect->copy);
    ptr = ((char *)&DUEL) + (effect->player & 1) * (int)sizeof(Ov002Player) + 0x18 + 0x400 + idx *
            4;
    Ov002_QueueRemoveFromPlayByGraveCopy(effect->player, ptr, 0);
    return 1;
}
