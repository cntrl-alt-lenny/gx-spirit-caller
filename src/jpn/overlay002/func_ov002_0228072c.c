#include "../game/ov002_duel.h"

extern unsigned int func_ov002_021afff0(unsigned int x);
extern int func_ov002_021c3c10(int player);
extern int func_0202e274(int unused0);
int func_ov002_0228072c(int player, int id) {
    int other;
    unsigned int index;
    Ov002CardWord *cards;
    switch (id) {
    case 0x169d: {
        index = func_ov002_021afff0(data_ov002_022cf08c.players[player & 1].deckCount);
        id = data_ov002_022cf08c.players[player & 1].deck[index].id;
        break;
    }
    case 0x1568:
        id = 0x161c;
        break;
    default:
        other = 1 - player;
        id = 0x161c;
        if (func_ov002_021c3c10(other) && data_ov002_022cf08c.players[other & 1].handCount) {
            index = func_ov002_021afff0(data_ov002_022cf08c.players[other & 1].handCount);
            id = data_ov002_022cf08c.players[(u32)other & 1].hand[index].id;
        } else if (data_ov002_022cf08c.players[other & 1].graveCount) {
            index = func_ov002_021afff0(data_ov002_022cf08c.players[other & 1].graveCount);
            cards = data_ov002_022cf08c.players[(u32)other & 1].grave;
            if (!func_0202e274(cards[index].id))
                id = cards[index].id;
        }
    }
    data_ov002_022cf08c.dialogResult = id;
    return id;
}
