#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_GetHandOrFieldFusionAction(int player, int area, int index);
void *Ov002_FindHandOrFieldFusionMaterial(int a)
{
    u32 i;
    i = 0;
    if (i < data_ov002_022cf08c.players[a & 1].handCount) {
        do {
            if (Ov002_GetHandOrFieldFusionAction(a, HAND, i))
                return &data_ov002_022cf08c.players[a & 1].hand[i];
            i++;
        } while (i < data_ov002_022cf08c.players[a & 1].handCount);
    }
    for (i = 0; (int)i <= 4; i++) {
        if (Ov002_GetHandOrFieldFusionAction(a, i, 0))
            return &data_ov002_022cf08c.players[a & 1].slots[i];
    }
    return 0;
}
