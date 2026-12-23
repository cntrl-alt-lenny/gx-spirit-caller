#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b890(int id);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224e518(int player, int unused, int key) {
    unsigned int i = 0;
    u8 hi, lo;
    int kind;
    if (i < data_ov002_022cf16c.players[player & 1].handCount) {
        hi = (u16)key >> 8;
        lo = key;
        do {
            int id = data_ov002_022cf16c.players[player & 1].hand[i].id;
            if (hi == func_0202b878(id) && lo == func_0202b890(id)) {
                func_ov002_02253458(player, 11, i);
            }
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].handCount);
    }
    i = 0;
    if (i < data_ov002_022cf16c.players[player & 1].deckCount) {
        hi = (u16)key >> 8;
        lo = key;
        kind = 13;
        do {
            int id = data_ov002_022cf16c.players[player & 1].deck[i].id;
            if (hi == func_0202b878(id) && lo == func_0202b890(id)) {
                func_ov002_02253458(player, kind, i);
            }
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
    }
}
