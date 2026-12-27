#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 side : 1;
    u16 idx : 5;
    u16 pad2 : 10;
    u16 pad3 : 6;
    u16 val : 9;
    u16 pad4 : 1;
    u16 f6;
    u16 f8;
} S;

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);

int Ov002_ResolveApplySelfEffectPer300(S *p) {
    int side = p->side;
    int idx = p->idx;
    Ov002Slot *e = &data_ov002_022cf08c.players[side & 1].slots[idx];
    if (p->val != e->card.index * 2 + e->card.player)
        return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[idx].active != 0)
        Ov002_QueueAddSlotEffect(side, idx, p->f0, 0x12, (u16)(p->f8 * 300));
    return 0;
}
