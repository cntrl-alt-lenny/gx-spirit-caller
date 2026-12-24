#include "../game/ov002_duel.h"

struct S022297e0 { u16 f0; u16 bit0:1; u16 rest:15; };

extern int Ov002_IsTargetStillThere(struct S022297e0 *self, int a, u32 *out);
extern int func_ov002_02257564(struct S022297e0 *self, int a, int b);
extern int Ov002_GetSlotBaseDefense(int bit, int i);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int Ov002_ResolveUnity(struct S022297e0 *self) {
    u32 v;
    if (Ov002_IsTargetStillThere(self, 0, &v)) {
        int a = v & 0xff;
        int b = ((u16)v >> 8) & 0xff;
        if (func_ov002_02257564(self, a, b)) {
            int i;
            int sum = 0;
            for (i = 0; i <= 4; i++) {
                if (data_ov002_022cf08c.players[self->bit0 & 1].slots[i].active != 0) {
                    sum += Ov002_GetSlotBaseDefense(self->bit0, i);
                }
            }
            Ov002_QueueAddSlotEffect(a, b, self->f0, 2, (u16)sum);
        }
    }
    return 0;
}
