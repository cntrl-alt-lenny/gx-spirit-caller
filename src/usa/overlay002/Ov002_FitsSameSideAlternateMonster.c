/* Ov002_FitsSameSideAlternateMonster: guard c<5, guard b==(Ov002_GetTargetSlot(effect,0)&0xff),
 * then forward (effect,b,c) to Ov002_IsAlternateEffectTarget. */
#include "../game/ov002_effect.h"

struct Ov002Effect;
extern unsigned short Ov002_GetTargetSlot(struct Ov002Effect *effect, int index);
extern int Ov002_IsAlternateEffectTarget(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSameSideAlternateMonster(Ov002Effect *effect, int b, int c) {
    if (c >= 5) return 0;
    if (b != (Ov002_GetTargetSlot(effect, 0) & 0xff)) return 0;
    return Ov002_IsAlternateEffectTarget(effect, b, c);
}
