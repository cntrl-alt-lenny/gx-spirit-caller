#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 index:5; u16 rest:10; };
struct State { char pad[0x5a8]; int state; int selected; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int func_ov002_022574ac(void *arg0, int arg1);
extern int func_ov002_022106c4(int a, int b, int c);
extern void Ov002_AiPickTarget(int a, int b, int (*c)(int,int,int));
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern void func_ov002_0226b168(int player, int slot);
extern void Ov002_SendHandCardToGrave(void *a, void *b, void *c);
extern void Ov002_QueueRemoveSlotEffectForCopy(int arg0, int arg1, int arg2);
extern void Ov002_QueueAddSlotEffectForCopy(int arg0, int arg1, int arg2, unsigned short arg3);
int Ov002_ResolveLevelConversionLab(struct Self *self, int arg1) {
    int selected, mode, value;
    Ov002CardWord *slot;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_022574ac(self, arg1) == 0) return 0;
        if (data_ov002_022cd664[self->side] == 1) {
            Ov002_AiPickTarget(self->side, self->id, func_ov002_022106c4);
        } else {
            func_ov002_021ae320(self->side, 0x49);
            func_ov002_02259204((int)func_ov002_022106c4);
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) return 0x80;
        selected = data_ov002_022cf08c.selectedIndex;
        data_ov002_022ce1a8.selected = selected;
        slot = &data_ov002_022cf08c.players[self->side & 1].hand[selected];
        Ov002_QueueShowHandCard(self->side, slot->index * 2 + slot->player);
        return 0x7e;
    case 0x7e:
        func_ov002_0226b168(self->side, self->index);
        return 0x7d;
    case 0x7d:
        mode = data_ov002_022cf08c.replyValues[0];
        if (mode == 1) {
            Ov002_SendHandCardToGrave(self->side, &data_ov002_022cf08c.players[self->side & 1].hand[data_ov002_022ce1a8.selected], 0);
        } else {
            slot = &data_ov002_022cf08c.players[self->side & 1].hand[data_ov002_022ce1a8.selected];
            value = slot->index * 2 + slot->player;
            Ov002_QueueRemoveSlotEffectForCopy(value, self->id, 1);
            Ov002_QueueAddSlotEffectForCopy(value, self->id, 1, (u16)mode);
        }
        return 0;
    }
    return 0;
}
