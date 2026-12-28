#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

int Ov002_ResolveApplyCalculatedMonsterEffects(Ov002Effect *effect) {
    int i;

    for (i = 0; i < 5; i++) {
        if (Ov002_EffectStillFitsSlot(effect, effect->player, i)) {
            int value = 0;
            switch (effect->id) {
            case LIMITER_REMOVAL:
                value = Ov002_GetSlotAttack(effect->player, i) / 5;
                if (value >= 0xffff) {
                    value = 0xffff;
                }
                break;
            case PYRAMID_ENERGY:
                value = effect->targets[0];
                break;
            case D_TRIBE:
                value = TURN.serial;
                break;
            case THE_BIG_MARCH_OF_ANIMALS:
                value = Ov002_CountFaceUpMonstersOfType(effect->player, 11) * 200;
                break;
            }
            Ov002_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, (u16)value);
        }
    }
    return 0;
}
