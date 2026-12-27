#include "game/ov002_areas.h"

typedef struct { unsigned int value : 13; unsigned int rest : 19; } Card;
extern int gOv002_Battle[];
extern Card gOv002_SavedBattleSlots[];
extern Card gOv002_SavedTargetSlot[];
extern char data_ov002_022cf16c[];

int Ov002_GetRawCardIdAt(int player, int area, int index) {
    int sum;
    Card *p;
    switch (area) {
    case EXTRA_DECK:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + index * 4 + 0x3a0))->value;
    case DECK:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + index * 4 + 0x260))->value;
    case GRAVE:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + index * 4 + 0x418))->value;
    case REMOVED:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + index * 4 + 0x5d0))->value;
    case HAND:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + index * 4 + 0x120))->value;
    }
    sum = area + index;
    if (sum > FIELD_SLOT) {
        if (player == gOv002_Battle[0] && area == gOv002_Battle[7])
            p = gOv002_SavedBattleSlots;
        else
            p = gOv002_SavedTargetSlot;
        return p->value;
    }
    return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + sum * 0x14 + 0x30))->value;
}

