#include "game/ov002_areas.h"

extern char data_ov002_022cf16c[];
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForBigEye(int player, int unused1, int unused2)
{
    int i = 0;
    char *row = data_ov002_022cf16c + (player & 1) * 0x868;

    for (; i < *(unsigned int *)(row + 0x10) && i < 5; i++)
        Ov002_AddToCardList(player, DECK, i);
}
