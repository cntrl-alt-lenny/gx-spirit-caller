#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);
extern void Ov002_RequestDieRoll(int player, int slot);

/* Every monster that the effect fits gets a lasting effect worth 100 times the die. */
int Ov002_ResolveRollForMonsterStatChange(Ov002Effect *effect) {
    int slot;
    int player;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                    Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 2,
                            (u16)(DUEL.replyValues[0] * 100));
                }
            }
        }
        return 0;
    }
    return 0;
}
