#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224e430(int player, int unused, int key) {
    unsigned int i = 0;
    u8 hi, lo;
    int kind;
    if (i < data_ov002_022cf08c.players[player & 1].handCount) {
        hi = (u16)key >> 8;
        lo = key;
        do {
            int id = data_ov002_022cf08c.players[player & 1].hand[i].id;
            if (hi == func_0202b824(id) && lo == func_0202b83c(id)) {
                func_ov002_02253370(player, 11, i);
            }
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].handCount);
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].deckCount) {
        hi = (u16)key >> 8;
        lo = key;
        kind = 13;
        do {
            int id = data_ov002_022cf08c.players[player & 1].deck[i].id;
            if (hi == func_0202b824(id) && lo == func_0202b83c(id)) {
                func_ov002_02253370(player, kind, i);
            }
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
}
