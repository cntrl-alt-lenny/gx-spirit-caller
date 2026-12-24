#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_0223c918(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);
extern void func_ov002_0224fb58(int player, int unused, int mode);
void Ov002_ListCardsForDragonsMirror(int player, int unused, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        if (i < data_ov002_022cf16c.players[player & 1].extraCount) {
            Ov002CardWord *row = data_ov002_022cf16c.players[player & 1].extra;
            Ov002Player *base = &data_ov002_022cf16c.players[player & 1];
            do {
                int id = row->id;
                if (Card_GetType(id) == 1 && func_ov002_021ca3f0(player, id) != 0 && func_ov002_0223c918(player, id) != 0) {
                    Ov002_AddToCardList(player, 12, i);
                }
                i++;
                row++;
            } while (i < base->extraCount);
        }
    } else {
        func_ov002_0224fb58(player, unused, mode);
    }
}
