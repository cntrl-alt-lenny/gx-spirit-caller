#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_GetFrame(int x);
extern int Card_GetLevel(int x);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_0224dff4(int side, int unused1, int unused2)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf08c.players[side & 1].deckCount) {
        do {
            int id = data_ov002_022cf08c.players[side & 1].deck[i].id;
            if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && Card_GetLevel(id) <= 3)
                Ov002_AddToCardList(side, 13, i);
            i++;
        } while (i < data_ov002_022cf08c.players[side & 1].deckCount);
    }
}
