#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 pad:15; u16 x4; struct { u16 low:8; u16 high:8; } x6; char p[12]; u32 a:9; u32 b:1; u32 c:1; u32 d:1; u32 rest:20; };
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int Ov002_AskYesNo(int x);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern int func_ov002_0223fc8c(void *arg0, int arg1, int arg2);
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
int func_ov002_0224470c(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (self->side != self->d && self->side == self->b && Ov002_CountFittingSlots(self)) {
            if (data_ov002_022cd664[self->side] == 1) data_ov002_022cf08c.dialogResult = 1;
            else Ov002_AskYesNo(0x13a);
            data_ov002_022ce1a8.state++;
            return 0;
        }
        return 1;
    case 1:
    case 4:
        if (!data_ov002_022cf08c.dialogResult) return 1;
        Ov002_StartSlotSelection(self->side, self->id, (int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
    case 5:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            if (Ov002_CountFittingSlots(self) >= 2 && self->x6.high < 2) {
                data_ov002_022ce1a8.state++;
                return 0;
            }
            return 1;
        }
        data_ov002_022ce1a8.state -= 2;
        return 0;
    case 3:
        if (data_ov002_022cd664[self->side] == 1) data_ov002_022cf08c.dialogResult = 1;
        else Ov002_AskYesNo(0x13b);
        data_ov002_022ce1a8.state++;
        return 0;
    default: return 0;
    }
}
