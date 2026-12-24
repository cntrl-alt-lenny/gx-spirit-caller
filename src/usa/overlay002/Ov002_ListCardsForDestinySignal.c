#include "../game/ov002_duel.h"



extern int Card_IsDestinyHero(int a0);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021c37e4(int side, int index);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForDestinySignal(int a, int unused1, int unused2) {
    u32 player = a & 1;
    u32 i = 0;
    int id;


    if (i < data_ov002_022cf08c.players[player].handCount) {


        do {
            id = data_ov002_022cf08c.players[player].hand[i].id;
            if (Card_IsDestinyHero(id) != 0 && func_ov002_021c37e4(a, data_ov002_022cf08c.players[player].hand[i].index * 2 + data_ov002_022cf08c.players[player].hand[i].player) <= 4 && func_ov002_021ca360(a, id) != 0)
                Ov002_AddToCardList(a, 11, i);
            i++;

        } while (i < data_ov002_022cf08c.players[player].handCount);
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[player].deckCount) {


        do {
            id = data_ov002_022cf08c.players[player].deck[i].id;
            if (Card_IsDestinyHero(id) != 0 && (int)Card_GetLevel(id) <= 4 && func_ov002_021ca360(a, id) != 0)
                Ov002_AddToCardList(a, 13, i);
            i++;

        } while (i < data_ov002_022cf08c.players[player].deckCount);
    }
}
