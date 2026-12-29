#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_summon_rules.h"

s32 Ov002_CanActivateMausoleumOfTheEmperor(Ov002Effect *arg)
{
    s32 player = arg->player ^ arg->swapPlayer;
    s32 side = player & 1;
    u32 j;
    s32 i;
    s32 limit;
    u32 *p;

    if ((gOv002_Duel.players[side].slots[PLAYER_EFFECTS].flags >> 17) & 1) {
        return 0;
    }
    i = 1;
    limit = 1000;
    for (; i <= 3; i++) {
        if (gOv002_Duel.players[side].lifePoints <= limit) {
            break;
        }
        for (j = 0; j < gOv002_Duel.players[side].handCount; j++) {
            if (Ov002_GetNormalSummonOrSetMaskByMode(player, gOv002_Duel.players[side].hand[j].index * 2 + gOv002_Duel.players[side].hand[j].player, 1, i)) {
                return 1;
            }
        }
        limit += 1000;
    }
    return 0;
}
