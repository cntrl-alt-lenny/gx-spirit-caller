#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int func_ov002_021d5918(Ov002Effect *, int, int, u16, u16 c5, u16 c0);

int func_ov002_02227a50(Ov002Effect *effect) {
    int outer, inner;

    for (outer = 0; outer < 2; outer++) {
        for (inner = 0; inner <= 4; inner++) {
            if (Ov002_EffectStillFitsSlot(effect, outer, inner) != 0) {
                func_ov002_021d5918(effect, outer, inner, effect->id, 3, 0);
            }
        }
    }
    return 0;
}
