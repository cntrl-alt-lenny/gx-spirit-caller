#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 index:5; u16 rest:10; u16 pad[4]; u16 result; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int func_ov002_021b9d20(int arg0, int arg1);
extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_AskForNumber(int text, int secondText, int minimum, int maximum);
extern void func_ov002_021d90f0(int a, int b, int c);
int Ov002_StartChooseSpellCounterAmount(struct Obj *self) {
    int i;
    int count;
    switch (data_ov002_022ce1a8.step) {
    case 0:
        count = func_ov002_021b9d20(self->side, self->index);
        for (i = 1; i < count; i++) {
            self->result = i;
            if (Ov002_CountFittingSlots(self) != 0) break;
        }
        if (data_ov002_022cd664[self->side] == 1)
            data_ov002_022cf08c.dialogResult = count;
        else
            Ov002_AskForNumber(0x13d, 0x13e, i, count);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        self->result = data_ov002_022cf08c.dialogResult;
        func_ov002_021d90f0(self->side, self->index, -data_ov002_022cf08c.dialogResult);
        return 1;
    default:
        return 1;
    }
}
