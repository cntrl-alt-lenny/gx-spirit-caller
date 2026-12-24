#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int step; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern void func_ov002_0223e12c(struct Self *self, int arg1);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
int func_ov002_0223f4cc(struct Self *self, int arg1) {
    switch (data_ov002_022ce1a8.step) {
    case 0:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        func_ov002_0223e12c(self, arg1);
        Ov002_StartSlotSelection(self->side, self->id, (int)Ov002_EffectFitsSlot);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            return 1;
        }
        data_ov002_022ce1a8.step--;
        return 0;
    }
    return 1;
}
