#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_02030808(int a);
extern int func_02030b84(int a0);
extern int func_ov002_021ca440(int arg0, int arg1);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253458(int player, int area, int index);
void func_ov002_0224a778(int player) {
    unsigned idx = 0;
    if (data_ov002_022cf16c.players[player & 1].handCount > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[player & 1].hand;
        Ov002Player *base = &data_ov002_022cf16c.players[player & 1];
        do {
            int id = row->id;
            if (func_0202e234(id) != 0 && func_ov002_021ca440(player, id) != 0) {
                func_ov002_02253458(player, 11, idx);
            }
            idx++;
            row++;
        } while (idx < base->handCount);
    }
    idx = 0;
    if (data_ov002_022cf16c.players[player & 1].deckCount > idx) {
        int id;
        Ov002CardWord *row = data_ov002_022cf16c.players[player & 1].deck;
        Ov002Player *base = &data_ov002_022cf16c.players[player & 1];
        do {
            id = row->id;
            if (func_0202e234(id) != 0 && func_ov002_021ca440(player, id) != 0) {
                if (func_ov002_021b3fd8(player, 11, 0x12a1, row->index * 2 + row->player) == 0) {
                    func_ov002_02253458(player, 13, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
    idx = 0;
    if (data_ov002_022cf16c.players[player & 1].extraCount > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[player & 1].extra;
        Ov002Player *base = &data_ov002_022cf16c.players[player & 1];
        do {
            int id = row->id;
            if (func_02030808(id) != 0 && func_02030b84(id) != 0 && func_ov002_021ca3f0(player, id) != 0) {
                func_ov002_02253458(player, 12, idx);
            }
            idx++;
            row++;
        } while (idx < base->extraCount);
    }
}
