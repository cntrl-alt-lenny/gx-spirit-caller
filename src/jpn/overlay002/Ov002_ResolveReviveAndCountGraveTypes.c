#include "../game/ov002_effect_steps.h"

extern int Ov002_CountInGraveByType(int player, int type);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);
extern int Ov002_TrySummonSingleGraveTarget(Ov002Effect *effect);

/* After the summon, each monster of types 11, 13 and 16 in the player's grave adds 200 to a value
 * that the other player's face-up monsters keep. */
int Ov002_ResolveReviveAndCountGraveTypes(Ov002Effect *effect) {
    int total;
    int i;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_TrySummonSingleGraveTarget(effect)) {
            return 0x7f;
        }
        break;
    case 0x7f:
        total = 0;
        total += Ov002_CountInGraveByType(effect->player, 11) * 200;
        total += Ov002_CountInGraveByType(effect->player, 13) * 200;
        total += Ov002_CountInGraveByType(effect->player, 16) * 200;
        if (total == 0) {
            return 0;
        }
        for (i = 0; i < MONSTER_SLOTS; i++) {
            if (SLOT(1 - effect->player, i).card.id && SLOT(1 - effect->player, i).faceUp) {
                Ov002_TryAddSlotEffect(effect, 1 - effect->player, i, effect->id, 2, (u16)total);
            }
        }
        break;
    }
    return 0;
}
