#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot,
        unsigned short keyOrSource, unsigned short kindAndParameter,
        unsigned short value);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveApplyToFittingSlotsAndPlayer(Ov002Effect *effect) {
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov002_EffectStillFitsSlot(effect, i, j) == 0) {
                continue;
            }
            if (Ov002_SlotHasEffect(i, j, effect->id) != 0) {
                continue;
            }
            Ov002_TryAddSlotEffect(effect, i, j, effect->id, 2, 0);
        }
    }
    Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
