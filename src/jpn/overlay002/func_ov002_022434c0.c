#include "../game/ov002_duel.h"

struct Self {
    u16 f0;
    u16 b0 : 1;
    u16 rest : 15;
};
struct Self02243508;
struct State { char pad[0x5b8]; int phase; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CountFittingSlotsOf(int a, int b);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern int func_ov002_02243420(struct Self02243508 *self, int arg1, int arg2);

int func_ov002_022434c0(struct Self *self) {
    switch (data_ov002_022ce1a8.phase) {
    case 0:
        if (Ov002_CountFittingSlotsOf((int)self, 1 - self->b0) < 2) return 0;
        if (Ov002_CountFittingSlotsOf((int)self, self->b0) < 1) return 0;
        func_ov002_021ae320(self->b0, 0x64);
        Ov002_StartSlotSelection(self->b0, self->f0, (int)func_ov002_02243420);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 2:
        Ov002_StartSlotSelection(self->b0, self->f0, (int)func_ov002_02243420);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 4:
        func_ov002_021ae320(self->b0, 0x7c);
        Ov002_StartSlotSelection(self->b0, self->f0, (int)func_ov002_02243420);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.phase++;
            return 0;
        }
        data_ov002_022ce1a8.phase--;
        return 0;
    }
    return 1;
}
