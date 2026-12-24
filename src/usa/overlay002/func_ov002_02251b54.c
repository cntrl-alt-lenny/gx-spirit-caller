#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern unsigned int Card_GetType(int id);
extern int func_ov002_021c97ac(int player, int kind, int extra);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_02251b54(int player, int card, int unused2) {
    unsigned i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].removedCount) {
        do {
            int id = data_ov002_022cf08c.players[player & 1].removed[i].id;
            if (Card_IsMonster(id) != 0 &&
                Card_GetType(id) == Card_GetType(card) &&
                func_ov002_021c97ac(player, 15, i) != 0)
                Ov002_AddToCardList(player, 15, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].removedCount);
    }
}
