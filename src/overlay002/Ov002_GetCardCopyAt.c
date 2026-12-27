#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef struct { u32 pad0:13; u32 flag:1; u32 pad1:8; u32 value:8; u32 pad2:2; } Card;
extern int gOv002_Battle[];
extern Card gOv002_SavedBattleSlots[];
extern Card gOv002_SavedTargetSlot[];
extern char data_ov002_022cf16c[];

int Ov002_GetCardCopyAt(int player, int area, int index) {
    int sum;
    Card *p;
    switch (area) {
    case EXTRA_DECK:
        p = (Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x3a0) + index;
        return p->value * 2 + p->flag;
    case DECK:
        p = (Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x260) + index;
        return p->value * 2 + p->flag;
    case GRAVE:
        p = (Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x418) + index;
        return p->value * 2 + p->flag;
    case REMOVED:
        p = (Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x5d0) + index;
        return p->value * 2 + p->flag;
    case HAND:
        p = (Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x120) + index;
        return p->value * 2 + p->flag;
    }
    sum = area + index;
    if (sum > FIELD_SLOT) {
        if (player == gOv002_Battle[0] && area == gOv002_Battle[7])
            p = gOv002_SavedBattleSlots;
        else
            p = gOv002_SavedTargetSlot;
        return p->value * 2 + p->flag;
    }
    p = (Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x30 + sum * 0x14);
    return p->value * 2 + p->flag;
}

