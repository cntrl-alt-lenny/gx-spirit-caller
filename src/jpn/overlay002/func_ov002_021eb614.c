#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side:1;
    unsigned short kind:5;
    unsigned short rest:10;
    unsigned short flags:6;
    unsigned short link:9;
    unsigned short extra:1;
} Card;

extern int Ov002_IsTrapMonster(int a0, int a1);
extern int func_ov002_021c1fa4(Card *card, int side, int slot, int check);
int func_ov002_021eb614(Card *card, int player, int idx)
{
    if (idx < 5) {
        if (Ov002_IsTrapMonster(player, idx) == 0) return 0;
    }
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[idx].card.player == card->link) return 0;
    return func_ov002_021c1fa4(card, player, idx, 0) != 0;
}
