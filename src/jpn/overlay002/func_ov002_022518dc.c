#include "../game/ov002_duel.h"



extern int func_0202ed3c(int a0);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021c37e4(int side, int index);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_022518dc(int a) {
    u32 player = a & 1;
    u32 i = 0;
    int id;


    if (i < data_ov002_022cf08c.players[player].handCount) {


        do {
            id = data_ov002_022cf08c.players[player].hand[i].id;
            if (func_0202ed3c(id) != 0 && func_ov002_021c37e4(a, data_ov002_022cf08c.players[player].hand[i].index * 2 + data_ov002_022cf08c.players[player].hand[i].player) <= 4 && func_ov002_021ca360(a, id) != 0)
                func_ov002_02253370(a, 11, i);
            i++;

        } while (i < data_ov002_022cf08c.players[player].handCount);
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[player].deckCount) {


        do {
            id = data_ov002_022cf08c.players[player].deck[i].id;
            if (func_0202ed3c(id) != 0 && (int)func_0202b854(id) <= 4 && func_ov002_021ca360(a, id) != 0)
                func_ov002_02253370(a, 13, i);
            i++;

        } while (i < data_ov002_022cf08c.players[player].deckCount);
    }
}
