#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
typedef Card021c1e44 Card;



extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021c1fa4(Card *card, int side, int slot, int check);
extern int Ov002_IsNormalMonsterInSlot(int arg0, int arg1);
int Ov002_FitsSlotJustiBreak(Card *card, int player, int idx)
{


    if (idx >= 5) return 0;

    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (func_ov002_021c1d64(card, player, idx) != 0) return 0;
    if (func_ov002_021c1fa4(card, player, idx, 0) != 0) {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0 ||
            data_ov002_022cf08c.players[player & 1].slots[idx].value != 0 ||
            Ov002_IsNormalMonsterInSlot(player, idx) == 0) return 1;
        return 0;
    }
    return 0;
}
