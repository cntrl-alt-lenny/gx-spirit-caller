#include "../game/ov002_duel.h"

struct F2 { u16 player:1; u16 idx:5; u16 rest:10; };
struct F4 { u16 pad:6; u16 field:9; u16 top:1; };
struct Node { u16 id; struct F2 f2; struct F4 f4; };

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int func_ov002_0222a8e0(struct Node *self) {
    int player = self->f2.player;
    int idx = self->f2.idx;
    int field = self->f4.field;
    Ov002CardWord *slot = &data_ov002_022cf08c.players[player & 1].slots[idx].card;
    if (field != slot->index * 2 + slot->player) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active != 0) {
        Ov002_QueueAddSlotEffect(player, idx, 0x16cb, 4, 0);
    }
    return 0;
}
