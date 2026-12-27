#include "game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int func_ov002_021d5a08(Ov002Effect *, int, int, unsigned short, unsigned short,
        unsigned short);
extern void Ov002_AddPlayerEffect(int player, int, int, int);

int func_ov002_0222daa4(Ov002Effect *effect) {
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov002_EffectStillFitsSlot(effect, i, j) == 0) {
                continue;
            }
            if (Ov002_SlotHasEffect(i, j, effect->id) != 0) {
                continue;
            }
            func_ov002_021d5a08(effect, i, j, effect->id, 2, 0);
        }
    }
    Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
