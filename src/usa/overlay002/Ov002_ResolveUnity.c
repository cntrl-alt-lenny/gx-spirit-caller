#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"


extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotBaseDefense(int bit, int i);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
int Ov002_ResolveUnity(Ov002Effect *self) {
    int v;
    if (Ov002_IsTargetStillThere(self, 0, &v)) {
        int a = v & 0xff;
        int b = ((u16)v >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, a, b)) {
            int i;
            int sum = 0;
            for (i = 0; i <= 4; i++) {
                if (gOv002_Duel.players[self->player & 1].slots[i].active != 0) {
                    sum += Ov002_GetSlotBaseDefense(self->player, i);
                }
            }
            Ov002_QueueAddSlotEffect(a, b, self->id, 2, (u16)sum);
        }
    }
    return 0;
}
