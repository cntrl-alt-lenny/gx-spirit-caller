#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_020307b4(int a);
extern int func_02030b30(int a0);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253370(int player, int area, int index);
void func_ov002_0224a690(int player) {
    unsigned idx = 0;
    if (data_ov002_022cf08c.players[player & 1].handCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].hand;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            int id = row->id;
            if (func_0202e1e0(id) != 0 && func_ov002_021ca360(player, id) != 0) {
                func_ov002_02253370(player, 11, idx);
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
            if (func_0202e1e0(id) != 0 && func_ov002_021ca360(player, id) != 0) {
                if (func_ov002_021b3ef8(player, 11, 0x12a1, row->index * 2 + row->player) == 0) {
                    func_ov002_02253370(player, 13, idx);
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
                func_ov002_02253370(player, 12, idx);
            }
            idx++;
            row++;
        } while (idx < base->extraCount);
    }
}
