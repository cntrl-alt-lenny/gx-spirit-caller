#include "../game/ov002_effect.h"

extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveDiffusionWaveMotion(Ov002Effect *effect) {
    int packed;
    if (Ov002_IsTargetStillThere(effect, 0, &packed) != 0) {
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, byte0, byte1) != 0) {
            Ov002_TryAddSlotEffect(effect, byte0, byte1, effect->id, 2, 1);
            Ov002_AddPlayerEffect(byte0, effect->id, 1, 0);
        }
    }
    return 0;
}
