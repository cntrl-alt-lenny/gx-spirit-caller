#include "../game/ov002_duel.h"

typedef struct { unsigned short bit0:1; unsigned short rest:15; } Bits;
typedef struct { unsigned short id; Bits flags; } Self;
typedef struct { char pad[0x5a8]; int state; } State;
extern State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_SendHandCardToGrave(void *a, void *b, void *c);
extern int Ov002_SendSlotToGrave(int a, int b, int c);
extern int func_ov002_0222c988(int a, int b, int c);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AiPickTarget(int a, int b, int (*c)(int,int,int));

int Ov002_ResolveLightOfJudgment(Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf08c.players[(1 - self->flags.bit0) & 1].handCount == 0) {
            if (Ov002_CountFittingSlots(self) == 0) return 0;
        }
        Ov002_QueueSetHandOpen(1 - self->flags.bit0, 1);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cd664[self->flags.bit0] == 1) {
            Ov002_AiPickTarget(self->flags.bit0, self->id, func_ov002_0222c988);
        } else {
            func_ov002_021ae320(self->flags.bit0, 0x3a);
            func_ov002_02259204((int)func_ov002_0222c988);
        }
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            if (data_ov002_022cf08c.selectedArea == 0xb) {
                Ov002_SendHandCardToGrave(1 - self->flags.bit0,
                    &data_ov002_022cf08c.players[(1 - self->flags.bit0) & 1].hand[data_ov002_022cf08c.selectedIndex], 1);
            } else {
                Ov002_SendSlotToGrave((int)self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            }
            Ov002_QueueSetHandOpen(1 - self->flags.bit0, 0);
            return 0;
        }
        return 0x7f;
    default:
        return 0;
    }
}
