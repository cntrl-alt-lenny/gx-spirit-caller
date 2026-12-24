#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int func_020307b4(int a);
extern int func_02030b30(int a0);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_AddToCardList(int player, int area, int index);
void Ov002_ListCardsForCathedralOfNobles(int player, int unused1, int unused2) {
    unsigned idx = 0;
    if (data_ov002_022cf08c.players[player & 1].handCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].hand;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && func_ov002_021ca360(player, id) != 0) {
                Ov002_AddToCardList(player, 11, idx);
            }
            idx++;
            row++;
        } while (idx < base->handCount);
    }
    idx = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > idx) {
        int id;
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0 && func_ov002_021ca360(player, id) != 0) {
                if (Ov002_SlotHasEffectValue(player, 11, 0x12a1, row->index * 2 + row->player) == 0) {
                    Ov002_AddToCardList(player, 13, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
    idx = 0;
    if (data_ov002_022cf08c.players[player & 1].extraCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].extra;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            int id = row->id;
            if (func_020307b4(id) != 0 && func_02030b30(id) != 0 && func_ov002_021ca310(player, id) != 0) {
                Ov002_AddToCardList(player, 12, idx);
            }
            idx++;
            row++;
        } while (idx < base->extraCount);
    }
}
