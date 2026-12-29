#include "../game/ov002_effect.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveDiffusionWaveMotion(Ov002Effect *effect) {
    int packed;
    if (Ov002_IsTargetStillThere(effect, 0, &packed) != 0) {
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, byte0, byte1) != 0) {
            Ov002_TryAddSlotEffect(effect, byte0, byte1, effect->id, 2, 1);
            Ov002_QueueAddPlayerEffect(byte0, effect->id, 1, 0);
        }
    }
    return 0;
}
