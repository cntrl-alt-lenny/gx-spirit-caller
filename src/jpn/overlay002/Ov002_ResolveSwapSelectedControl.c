#include "../game/ov002_duel.h"

typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 rest:10; u16 pad:6; u16 value:9; u16 end:1; } Card021c1e44;
typedef struct { char pad[0x5a8]; int state; int counter; } State;
extern State data_ov002_022ce1a8;

extern char data_ov002_022cf0c4[];

extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_CanChangeControl(int self, int idx, int id);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueSwapSlots(int flag, int b, int c);
extern int Ov002_CountFittingSlotsOf(int effect, int player);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
int Ov002_ResolveSwapSelectedControl(Card021c1e44 *self) {
    int side, off, row;
    Ov002Slot *slot;
    switch (data_ov002_022ce1a8.state) {
    case 0x80: {
        row = self->field * 20;
        side = self->flag0;
        off = (side & 1) * 0x868;
        slot = &data_ov002_022cf08c.players[side & 1].slots[self->field];
        if (self->value != slot->card.index * 2 + slot->card.player) return 0;
        if (*(u16 *)(data_ov002_022cf0c4 + off + row) == 0) return 0;
        if (Ov002_CountFittingSlotsOf((int)self, 1-side) == 0) return 0;
        Ov002_RequestChooseEffectTarget(1-self->flag0, self->f0, self->flag0);
        return 0x7d;
    }
    case 0x7d:
        data_ov002_022ce1a8.counter = (data_ov002_022cf08c.replyValues[0] >> 8) & 0xff;
        return 0x7c;
    case 0x7c:
        if (func_ov002_021c1d64(self, self->flag0, self->field) != 0) return 0;
        if (Ov002_CanChangeControl(self->flag0, self->field, self->f0) == 0) return 0;
        if (func_ov002_021c1d64(self, 1-self->flag0, data_ov002_022ce1a8.counter) != 0) return 0;
        if (Ov002_CanChangeControl(1-self->flag0, data_ov002_022ce1a8.counter, self->f0) == 0) return 0;
        Ov002_QueueAddSlotEffect(self->flag0, self->field, self->f0, 5, (u16)(1-self->flag0));
        Ov002_QueueAddSlotEffect(1-self->flag0, data_ov002_022ce1a8.counter, self->f0, 5, self->flag0);
        Ov002_QueueSwapSlots(self->flag0,
            (u16)((unsigned char)self->flag0 | ((unsigned char)self->field << 8)),
            (u16)((unsigned char)(1-self->flag0) | ((unsigned char)data_ov002_022ce1a8.counter << 8)));
        return 0;
    default: return 0;
    }
}
