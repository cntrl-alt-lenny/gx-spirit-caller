#include "../game/ov002_duel.h"

extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_ShouldOpenHand(int player);
extern int Card_IsFusion(int unused0);
int func_ov002_0228072c(int player, int id) {
    int other;
    unsigned int index;
    Ov002CardWord *cards;
    switch (id) {
    case 0x169d: {
        index = Ov002_Random(data_ov002_022cf08c.players[player & 1].deckCount);
        id = data_ov002_022cf08c.players[player & 1].deck[index].id;
        break;
    }
    case 0x1568:
        id = 0x161c;
        break;
    default:
        other = 1 - player;
        id = 0x161c;
        if (Ov002_ShouldOpenHand(other) && data_ov002_022cf08c.players[other & 1].handCount) {
            index = Ov002_Random(data_ov002_022cf08c.players[other & 1].handCount);
            id = data_ov002_022cf08c.players[(u32)other & 1].hand[index].id;
        } else if (data_ov002_022cf08c.players[other & 1].graveCount) {
            index = Ov002_Random(data_ov002_022cf08c.players[other & 1].graveCount);
            cards = data_ov002_022cf08c.players[(u32)other & 1].grave;
            if (!Card_IsFusion(cards[index].id))
                id = cards[index].id;
        }
    }
    data_ov002_022cf08c.dialogResult = id;
    return id;
}
