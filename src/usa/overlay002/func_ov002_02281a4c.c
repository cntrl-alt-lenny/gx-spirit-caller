#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int x);
extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_ShouldOpenHand(int player);

int func_ov002_02281a4c(int player, int slot) {
    unsigned int i;
    int a = 0;
    int b = 0;
    int id;
    int result;
    Ov002CardWord *entry;
    Ov002Player *row;
    if (Ov002_ShouldOpenHand(player)) {
        unsigned int kind = Card_GetType(data_ov002_022cf08c.players[player & 1].hand[slot].id);
        if (kind == 22) return 1;
        if (kind == 23) return 2;
        return 0;
    }

    i = 0;
    if (data_ov002_022cf08c.players[player & 1].handCount > i) {
    row = &data_ov002_022cf08c.players[player & 1];
    entry = row->hand;
    do {
        if (i < (row->handCount + 1) / 2) {
            id = entry->id;
            if (Card_IsMonster(id)) a++;
            else if (Card_GetType(id) == 22) b++;
        } else {
            if (Ov002_Random(2)) a++;
            else b++;
        }
        i++; entry++; } while (i < row->handCount);
    }
    result = (int)Ov002_Random(data_ov002_022cf08c.players[player & 1].handCount);
    return (result >= a) + (result >= a + b);
}
