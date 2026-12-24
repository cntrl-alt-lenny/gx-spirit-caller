#include "../game/ov002_duel.h"

struct Flags { u16 bit0:1; u16 slot:5; u16 rest:10; };
struct Self { u16 id; struct Flags flags; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int Ov002_StartCathedralOfNobles(struct Self *self) {
    switch (data_ov002_022ce1a8.step) {
    case 0:
        func_ov002_021ae320(self->flags.bit0, 0x3a);
        Ov002_StartSlotSelection(self->flags.bit0, self->id, (int)Ov002_EffectFitsSlot);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            data_ov002_022ce1a8.step++;
            return 0;
        } else {
            data_ov002_022ce1a8.step--;
            return 0;
        }
    case 2: {
        int c, b, a;
        a = data_ov002_022cf08c.selectedPlayer;
        b = data_ov002_022cf08c.selectedArea;
        c = data_ov002_022cf08c.selectedIndex;
        func_ov002_021e2a4c();
        Ov002_SendSlotWithoutSourceId(self, a, b + c);
        Ov002_SendSlotWithoutSourceId(self, self->flags.bit0, self->flags.slot);
        func_ov002_021e2b6c();
        return 1;
    }
    }
    return 1;
}
