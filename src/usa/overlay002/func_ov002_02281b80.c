#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int x);
extern int Ov002_CountMonstersInDeck(int idx);
extern int func_ov002_021ba574(unsigned int a, unsigned int b);

int func_ov002_02281b80(unsigned int player) {
    unsigned int i;
    int a = 0;
    int b = 0;
    int c = 0;

    int id;
    Ov002CardWord *entry;
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        entry = data_ov002_022cf08c.players[player & 1].grave;
        do {
            id = entry->id;
            if (Card_IsMonster(id)) a++;
            else if (Card_GetType(id) == 22) b++;
            else c++;
            i++;
            entry++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
    if (b > a && b >= c) {
        if (func_ov002_021ba574(player, 22)) return 1;
    }
    if (c > a || !Ov002_CountMonstersInDeck(player)) return 2;
    return 0;
}
