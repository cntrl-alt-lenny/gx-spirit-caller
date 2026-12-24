#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_0223c918(int a, int b);
extern void func_ov002_0224fb58(int player, int arg1, int mode);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForOverloadFusion(int player, int arg1, int mode) {
    if (mode == 0) {
        u32 i;
        Ov002CardWord *card;
        u32 count = data_ov002_022cf16c.players[player & 1].extraCount;
        i = 0;
        if (i < count) {
            card = data_ov002_022cf16c.players[player & 1].extra;
            do {
                int id = card->id;
                if (Card_GetAttribute(id) == 2 && Card_GetType(id) == 7 &&
                    func_ov002_021ca3f0(player, id) != 0 && func_ov002_0223c918(player, id) != 0) {
                    Ov002_AddToCardList(player, 12, i);
                }
                i++;
                card++;
            } while (i < data_ov002_022cf16c.players[player & 1].extraCount);
        }
    } else {
        func_ov002_0224fb58(player, arg1, mode);
    }
}
