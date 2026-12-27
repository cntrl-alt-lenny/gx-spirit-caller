#include "game/ov002_areas.h"

extern int gOv002_Battle[];
extern char gOv002_SavedBattleSlots[];
extern char gOv002_SavedTargetSlot[];
extern char data_ov002_022cf16c[];

void *Ov002_GetCardWord(int player, int area, int index) {
    int sum;
    switch (area) {
    case EXTRA_DECK:
        return data_ov002_022cf16c + (player & 1) * 0x868 + 0x3a0 + index * 4;
    case DECK:
        return data_ov002_022cf16c + (player & 1) * 0x868 + 0x260 + index * 4;
    case GRAVE:
        return data_ov002_022cf16c + (player & 1) * 0x868 + 0x418 + index * 4;
    case REMOVED:
        return data_ov002_022cf16c + (player & 1) * 0x868 + 0x5d0 + index * 4;
    case HAND:
        return data_ov002_022cf16c + (player & 1) * 0x868 + 0x120 + index * 4;
    }
    sum = area + index;
    if (sum > FIELD_SLOT) {
        if (player == gOv002_Battle[0] && area == gOv002_Battle[7])
            return gOv002_SavedBattleSlots;
        else
            return gOv002_SavedTargetSlot;
    }
    return data_ov002_022cf16c + (player & 1) * 0x868 + 0x30 + sum * 0x14;
}
