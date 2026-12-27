#include "game/ov002_areas.h"

/* Ov002_ListCardsForEntireSelectedArea: pick a per-player count table by kind (12-15),
 * then post kind to Ov002_AddToCardList for idx 0..count-1. */
#include "ov002_core.h"

extern int data_ov002_022cf0a0[];
extern int data_ov002_022cf0a8[];

void Ov002_ListCardsForEntireSelectedArea(int player, int unused, int kind) {
    int i;
    int count;

    switch (kind) {
    case GRAVE:
        count = *(int *)((char *)data_ov002_022cf0a0 + (player & 1) * 0x868);
        break;
    case EXTRA_DECK:
        count = *(int *)((char *)data_ov002_022cf0a4 + (player & 1) * 0x868);
        break;
    case REMOVED:
        count = *(int *)((char *)data_ov002_022cf0a8 + (player & 1) * 0x868);
        break;
    case DECK:
        count = *(int *)((char *)data_ov002_022cf09c + (player & 1) * 0x868);
        break;
    }

    for (i = 0; i < count; i++) {
        Ov002_AddToCardList(player, kind, i);
    }
}
