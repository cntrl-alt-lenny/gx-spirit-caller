#include "../game/ov002_duel.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_stats.h"

s32 Ov002_CountEnabledMonsters1A90(void)
{
    s32 i;
    s32 j;
    s32 count = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            switch (Ov002_GetSlotCardId(i, j)) {
            case 0x1a90:
            case 0x1a92:
            case 0x1a94:
            case 0x1a96: {
                u32 f = gOv002_Duel.players[i & 1].slots[j].flags;
                u32 h = gOv002_Duel.players[i & 1].slots[j].active;
                if ((h & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
                    count++;
                }
                break;
            }
            default:
                break;
            }
        }
    }
    return count;
}
