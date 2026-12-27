#include "game/ov002_areas.h"

/* Ov002_GetBattlePositionAt: area dispatcher. area in [11,15] -> 0. Otherwise if
 * (area+index) <= 10, read a u16 from the per-player cf0c2 table at
 * (area+index)*0x14. Else pick between cd3d8/cd3ec based on whether
 * (player, area) match the cd314 globals, and read u16 field +6. */
extern int gOv002_Battle[];
extern unsigned short gOv002_SavedBattleSlots[];
extern unsigned short gOv002_SavedTargetSlot[];
extern unsigned short data_ov002_022cf0c2[];

int Ov002_GetBattlePositionAt(int player, int area, int index) {
    int sum;
    unsigned short *p;
    switch (area) {
    case HAND:
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        return 0;
    }
    sum = area + index;
    if (sum > FIELD_SLOT) {
        if (player == gOv002_Battle[0] && area == gOv002_Battle[7])
            p = gOv002_SavedBattleSlots;
        else
            p = gOv002_SavedTargetSlot;
        return *(unsigned short *)((char *)p + 6);
    }
    return *(unsigned short *)((char *)data_ov002_022cf0c2 + (player & 1) * 0x868 + sum * 0x14);
}
