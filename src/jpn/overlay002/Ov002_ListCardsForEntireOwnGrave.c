#include "game/ov002_areas.h"

extern unsigned int data_ov002_022cf0a0[];
extern char data_ov002_022cf08c[];
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForEntireOwnGrave(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    unsigned int n = *(unsigned int *)((char *)data_ov002_022cf0a0 + (player & 1) * 0x868);
    if (n <= i)
        return;
    do {
        Ov002_AddToCardList(player, GRAVE, i);
        i++;
    } while (i < *(unsigned int *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x14));
}
