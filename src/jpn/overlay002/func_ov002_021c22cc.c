#include "../game/ov002_duel.h"

extern int func_ov002_021b9dec(int player, int index);
extern int func_0202e2a4(int unused0);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca43c();
int func_ov002_021c22cc(int player, int index) {
    int id = func_ov002_021b9dec(player, index);
    u32 flags;
    if (!id) return 0;
    if (id == 0x16f8) {
        u32 bits = data_ov002_022cf08c.players[player & 1].slots[index].flags;
        u32 h = data_ov002_022cf08c.players[player & 1].slots[index].active;
        if ((h & ~((bits >> 6) & 1)) & ~(((bits >> 1) | (bits >> 2)) & 1)) return 0;
    }
    if (func_0202e2a4(id)) return 0;
    flags = func_ov002_021ca43c();
    if (flags & 1) return 0;
    if (flags & 2) {
        if (func_0202e1e0(id)) return 0;
    }
    if (flags & 4) {
        if (!data_ov002_022cf08c.players[player & 1].slots[index].card.player) return 0;
    }
    if (flags & 8) {
        if (data_ov002_022cf08c.players[player & 1].slots[index].card.player == 1) return 0;
    }
    return 1;
}
