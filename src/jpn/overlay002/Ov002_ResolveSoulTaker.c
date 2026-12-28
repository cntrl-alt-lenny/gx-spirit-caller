#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_BeginEventGroup(void);
extern int Ov002_TryDestroySlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueGainLifePoints(int side, int amount);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveSoulTaker(Ov002Effect *effect) {
    int location;

    if (Ov002_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroySlot(effect, player, slot) != 0) {
                Ov002_QueueGainLifePoints(1 - effect->player, 1000);
            }
            Ov002_EndEventGroup();
        }
    }
    return 0;
}
