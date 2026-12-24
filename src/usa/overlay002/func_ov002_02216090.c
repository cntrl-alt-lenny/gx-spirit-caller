#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    u16 side:1; u16 rest2:15;
    u16 low4:2; u16 blocked:1; u16 rest4:13;
    u16 lo6:8; u16 hi6:8;
    u16 value;
};
struct State { char pad[0x5a8]; int mode; int mask; };
extern struct State data_ov002_022ce1a8;

extern int func_ov002_02215f14(unsigned short *p, unsigned short *out);
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_GetFittingSlots(void *self);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlots(int a, int b);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
int func_ov002_02216090(struct Self *self, int unused1) {
    if (self->blocked) return 0;
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        self->hi6 = 0;
        self->value = func_ov002_02215f14((u16 *)self, 0);
        if (self->value == 0xffff) return 0;
        self->hi6 = 1;
        return 0x7f;
    case 0x7f:
        if (Ov002_CountFittingSlots(self) > 1) {
            switch (self->id) {
            case 0x1540:
                data_ov002_022ce1a8.mask = Ov002_GetFittingSlots(self);
                return 0x78;
            case 0x17f2:
            case 0x195e:
                func_ov002_021ae320(self->side, 0x6d);
                break;
            default:
                func_ov002_021ae320(self->side, 0x62);
                break;
            }
            Ov002_StartSlotSelection(self->side, self->id, (int)func_ov002_02257564);
            return 0x7e;
        }
        data_ov002_022ce1a8.mask = Ov002_GetFittingSlots(self);
        return 0x78;
    case 0x7e: {
        if (Ov002_IsTargetPicked() == 0) return 0x7f;
        int sum = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
        int side = data_ov002_022cf08c.selectedPlayer;
        data_ov002_022ce1a8.mask = 1 << (sum + (side << 4));
        return 0x78;
    }
    case 0x78:
        Ov002_DestroySlots((int)self, data_ov002_022ce1a8.mask);
        return 0;
    default:
        return 0;
    }
}
