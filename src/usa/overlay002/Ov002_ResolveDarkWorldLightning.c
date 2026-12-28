#include "../game/ov002_effect_steps.h"

extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);

/* The player discards one card, but only if the target was destroyed. */
int Ov002_ResolveDarkWorldLightning(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_TryDestroyFirstTarget(effect) != 0) {
            return 0x7f;
        }
        break;
    case 0x7f:
        Ov002_RequestDiscard(effect->player, 1, 0, 0);
        break;
    }
    return 0;
}
