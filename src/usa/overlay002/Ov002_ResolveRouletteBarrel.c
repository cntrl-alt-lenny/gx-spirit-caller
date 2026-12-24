#include "../game/ov002_duel.h"

struct Self { u16 id; u16 bit:1; u16 value:5; u16 rest:10; u16 pad[4]; u16 choice; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int func_ov002_021e9d68(void *, int, int);
extern void func_ov002_0226b184(int arg0, int arg1, int arg2);
extern int func_ov002_02257844(void *self, int player, int (*fn)(void *, int, int));
extern void func_ov002_021ae5c4(int p, unsigned int b, unsigned int c);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlot(int arg0, int arg1, int arg2);
int Ov002_ResolveRouletteBarrel(struct Self *self) {
    unsigned a, b;
    int i;
    switch (data_ov002_022ce1a8.state) {
    case 128:
        func_ov002_0226b184(self->bit, self->value, 2);
        return 127;
    case 127:
        b = data_ov002_022cf08c.replyValues[1];
        a = data_ov002_022cf08c.replyValues[0];
        if (a != b) {
            if (data_ov002_022cd664[self->bit] == 1) {
                if (a <= b) a = b;
                self->choice = a;
                if (func_ov002_02257844(self, 1-self->bit, func_ov002_021e9d68)) {
                    data_ov002_022cf08c.dialogResult = 1 << a;
                } else {
                    b = data_ov002_022cf08c.replyValues[1];
                    a = data_ov002_022cf08c.replyValues[0];
                    if (a >= b) a = b;
                    data_ov002_022cf08c.dialogResult = 1 << a;
                }
            } else {
                func_ov002_021ae5c4(0x140, 1, (1 << a) + (1 << b));
            }
        } else {
            data_ov002_022cf08c.dialogResult = 1 << a;
        }
        return 126;
    case 126:
        for (i = 1; i <= 6; i++) {
            if (data_ov002_022cf08c.dialogResult & (1 << i)) self->choice = i;
        }
        if (Ov002_CountSlotsWhere(self, func_ov002_021e9d68) == 0) return 0;
        func_ov002_021ae320(self->bit, 0x6d);
        Ov002_StartSlotSelection(self->bit, self->id, (int)func_ov002_021e9d68);
        return 125;
    case 125:
        if (Ov002_IsTargetPicked() == 0) return 126;
        Ov002_DestroySlot((int)self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
        return 0;
    default:
        return 0;
    }
}
