#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_0223c828(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);
extern void func_ov002_0224fa70(int player, int unused, int mode);
void Ov002_ListCardsForDragonsMirror(int player, int unused, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        if (i < data_ov002_022cf08c.players[player & 1].extraCount) {
            Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].extra;
            Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
            do {
                int id = row->id;
                if (Card_GetType(id) == 1 && func_ov002_021ca310(player, id) != 0 && func_ov002_0223c828(player, id) != 0) {
                    Ov002_AddToCardList(player, 12, i);
                }
                i++;
                row++;
            } while (i < base->extraCount);
        }
    } else {
        func_ov002_0224fa70(player, unused, mode);
    }
}
