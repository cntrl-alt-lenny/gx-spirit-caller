#include "game/ov002_duel.h"

extern int func_ov002_0223b468(int key);
extern int func_ov002_0223b4c4(int key, int idx);
extern int Card_HasSameName(int a, int b);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForCentrifugalField(int player, int unused, int key) {
    int i;
    int j;
    int count;
    int id;
    Ov002CardWord *row;
    unsigned int side;
    count = func_ov002_0223b468(key);
    side = player & 1;
    i = 0;
    if (data_ov002_022cf16c.players[side].graveCount > i) {
    row = data_ov002_022cf16c.players[side].grave;
    do {
        id = row->id;
        for (j = 0; j < count; j++) {
            if (Card_HasSameName(func_ov002_0223b4c4(key, j), id) != 0) {
                if (func_ov002_021c33e4(player, player, i) != 0) {
                    Ov002_AddToCardList(player, 14, i);
                    break;
                }
            }
        }
        i++;
        row++;
    } while (i < data_ov002_022cf16c.players[side].graveCount);
}
}
