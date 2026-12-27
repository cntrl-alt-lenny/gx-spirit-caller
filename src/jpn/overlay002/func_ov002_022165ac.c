#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int func_ov002_021d5918(void *, int, int, unsigned short, unsigned short, unsigned short e);

int func_ov002_022165ac(Ov002Effect *effect) {
    int target;
    unsigned short location;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, &target) != 0) {
        location = (unsigned short)target;
        player = target & 0xff;
        slot = (location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            func_ov002_021d5918(effect, player, slot, effect->id, 2, 0);
        }
    }
    return 0;
}
