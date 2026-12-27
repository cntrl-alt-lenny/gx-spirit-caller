#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern s32 Ov002_GetNormalSummonOrSetMaskByMode(s32 player, s32 copy, s32 mode, s32 option);

struct Hdr {
    u16 pad;
    u16 b0 : 1;
    u16 mid : 13;
    u16 b14 : 1;
    u16 b15 : 1;
};

s32 Ov002_CanActivateMausoleumOfTheEmperor(struct Hdr *arg)
{
    s32 player = arg->b0 ^ arg->b14;
    s32 side = player & 1;
    u32 j;
    s32 i;
    s32 limit;
    u32 *p;

    if ((data_ov002_022cf08c.players[side].slots[PLAYER_EFFECTS].flags >> 17) & 1) {
        return 0;
    }
    i = 1;
    limit = 1000;
    for (; i <= 3; i++) {
        if (data_ov002_022cf08c.players[side].lifePoints <= limit) {
            break;
        }
        for (j = 0; j < data_ov002_022cf08c.players[side].handCount; j++) {
            if (Ov002_GetNormalSummonOrSetMaskByMode(player, data_ov002_022cf08c.players[side].hand[j].index * 2 + data_ov002_022cf08c.players[side].hand[j].player, 1, i)) {
                return 1;
            }
        }
        limit += 1000;
    }
    return 0;
}
