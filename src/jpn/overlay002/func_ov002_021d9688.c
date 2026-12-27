#include "../game/ov002_duel.h"

typedef struct { u16 value; u16 kind:4; u16 rest:12; } Link;
typedef struct { u32 low:9; u32 player:1; u32 rest:22; } Context;

extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
int func_ov002_021d9688(Link *p, Context *ctx)
{
    if (p->kind == 10) {
        int player = (unsigned char)p->value;
        u32 row = (unsigned char)(p->value >> 8);
        u32 flags = *(u32 *)ctx;
        if (player != ctx->player) {
            if (data_ov002_022cf08c.players[player & 1].slots[row].card.id == 0x18d1) {
                Ov002_TryTriggerEffect(((u32)player << 31 & 0x80000000) | 0x2c4e18d1, (u16)(data_ov002_022cf08c.players[player & 1].slots[row].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[row].card.player), flags);
            }
        }
    }
    return 0;
}
