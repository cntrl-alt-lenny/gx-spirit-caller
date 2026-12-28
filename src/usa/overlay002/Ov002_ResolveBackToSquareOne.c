#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveBackToSquareOne(Ov002Effect *effect) {
    int location;

    if (Ov002_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_ReturnSlotToDeck(effect, player, slot);
        }
    }
    return 0;
}
