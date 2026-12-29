#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_summon.h"

/* After the summon, each monster of types 11, 13 and 16 in the player's grave adds 200 to a value
 * that the other player's face-up monsters keep. */
int Ov002_ResolveReviveAndWeakenByGraveTypes(Ov002Effect *effect) {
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
