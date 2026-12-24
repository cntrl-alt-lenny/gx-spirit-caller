#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int player, int index);
extern int Card_IsToken(int unused0);
extern int Card_IsMonster(int x);
extern int Ov002_GetRemoveInsteadMask();
int func_ov002_021c22cc(int player, int index) {
    int id = Ov002_GetSlotCardId(player, index);
    u32 flags;
    if (!id) return 0;
    if (id == 0x16f8) {
        u32 bits = data_ov002_022cf08c.players[player & 1].slots[index].flags;
        u32 h = data_ov002_022cf08c.players[player & 1].slots[index].active;
        if ((h & ~((bits >> 6) & 1)) & ~(((bits >> 1) | (bits >> 2)) & 1)) return 0;
    }
    if (Card_IsToken(id)) return 0;
    flags = Ov002_GetRemoveInsteadMask();
    if (flags & 1) return 0;
    if (flags & 2) {
        if (Card_IsMonster(id)) return 0;
    }
    if (flags & 4) {
        if (!data_ov002_022cf08c.players[player & 1].slots[index].card.player) return 0;
    }
    if (flags & 8) {
        if (data_ov002_022cf08c.players[player & 1].slots[index].card.player == 1) return 0;
    }
    return 1;
}
