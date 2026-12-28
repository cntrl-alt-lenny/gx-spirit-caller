#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestDieRoll(int player, int slot);
extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);

/* If the target still fits, rolls a die and tries to destroy it on 2 to 5. */
int Ov002_ResolveDestroyOnDieTwoThroughFive(Ov002Effect *effect) {
    int pair;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            pair = Ov002_GetTargetSlot(effect, 0);
            if (Ov002_EffectStillFitsSlot(effect, (u8)pair, (u8)((u16)pair >> 8))) {
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7e;
    case 0x7e:
        if (DUEL.replyValues[0] != 1 && DUEL.replyValues[0] != 6) {
            Ov002_TryDestroyFirstTarget(effect);
        }
        return 0;
    }
    return 0;
}
