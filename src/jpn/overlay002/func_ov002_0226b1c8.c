#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int x);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_GoesToGrave(int arg0);
int func_ov002_0226b1c8(int player, int kind, int slot) {
    int f1, f4, f8, f16, f32, id;
    unsigned short flags;
    if (player == data_ov002_022cf08c.requestPlayer && kind == 0xb) {
        flags = data_ov002_022cf08c.requestValues[1];
        f1 = flags & 1;
        f4 = flags & 4;
        f8 = flags & 8;
        f16 = flags & 16;
        f32 = flags & 32;
        id = data_ov002_022cf08c.players[player & 1].hand[slot].id;
        if (f1 && Card_IsMonster(id) == 0) return 0;
        if (f8 && Card_GetType(id) != 0x16) return 0;
        if (f4 && Card_GetType(id) != 0x17) return 0;
        if (Ov002_SlotHasEffectValue(player, 0xb, 0x12a1, data_ov002_022cf08c.players[player & 1].hand[slot].index * 2 + data_ov002_022cf08c.players[player & 1].hand[slot].player)) return 0;
        if (f16 && f32) {
            if (Ov002_GoesToGrave(data_ov002_022cf08c.players[player & 1].hand[slot].index * 2 + data_ov002_022cf08c.players[player & 1].hand[slot].player) == 0) return 0;
        }
        return 0x800;
    }
    return 0;
}
