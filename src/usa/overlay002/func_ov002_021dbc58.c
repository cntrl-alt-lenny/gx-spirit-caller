#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 flag0:1;
    u16 field:5;
    u16 rest:8;
    u16 flag14:1;
    u16 unused:1;
    u16 pad:4;
    u16 flag4:1;
    u16 rest4:11;
} Card021c1e44;

extern unsigned int func_0202b824(int id);
extern int func_ov002_021bad9c(int player, int code, int arg);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021c1fa4(Card021c1e44 *a0, int a1, int a2, int a3);
/* Original caller supplies the card id as a third, unused argument. */
extern int func_ov002_021c2250(int self, int arg1, int id);
int func_ov002_021dbc58(Card021c1e44 *a, int player, int slot, int mode, int check)
{
    int id = data_ov002_022cf08c.players[player & 1].slots[slot].card.id;
    if (id == 0) return 0;
    if (data_ov002_022cf08c.leavingSlots & (1 << (slot + (player << 4)))) return 0;
    if (func_ov002_021c1d64(a, player, slot) != 0) return 0;
    if (check != 0) {
        if (func_ov002_021c1fa4(a, player, slot, 0) == 0) return 0;
    }
    if (mode == 15) {
        if (func_ov002_021c2250(player, slot, a->f0) == 0) return 0;
    }
    if (check != 0 && id == 0x169f && data_ov002_022cf08c.players[player & 1].slots[slot].active != 0 && player == 1 - (a->flag0 ^ a->flag14)) {
        if (func_ov002_021bad9c(player, 0x1683, -1) != 0) return 0;
    }
    if (a->flag4 && check != 0 && player == 1 - (a->flag0 ^ a->flag14) && slot >= 5 && func_0202b824(id) == 0x17) {
        if (id != 0x1258 || !((data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 3) & 1)) return 0;
    }
    return 1;
}
