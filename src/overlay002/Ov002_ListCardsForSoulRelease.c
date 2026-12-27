#include "game/ov002_areas.h"

struct CountBlock { unsigned int count; char pad[0x864]; };
extern char data_ov002_022cf16c[];
extern struct CountBlock data_ov002_022cf180[];
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForSoulRelease(int player, int unused1, int unused2) {
    unsigned int i = 0;
    int p = 1 - player;
    char *base;
    if (data_ov002_022cf180[p & 1].count > i) {
        base = data_ov002_022cf16c + (p & 1) * 0x868;
        do {
            Ov002_AddToCardList(p, GRAVE, i);
            i++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
    i = 0;
    if (data_ov002_022cf180[player & 1].count > i) {
        base = data_ov002_022cf16c + (player & 1) * 0x868;
        do {
            Ov002_AddToCardList(player, GRAVE, i);
            i++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
