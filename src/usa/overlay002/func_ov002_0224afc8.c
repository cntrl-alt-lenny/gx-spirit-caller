#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_GetLevel(int id);
extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int a, int b);

void func_ov002_0224afc8(int player, int unused1, int unused2)
{
    unsigned int i;

    i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        do {
            int id = data_ov002_022cf08c.players[player & 1].deck[i].id;
            if (Card_IsMonster(id) && Card_GetLevel(id) <= 4 && Card_GetType(id) == 0xf)
                Ov002_AddToCardList(player, 0xd, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
}
