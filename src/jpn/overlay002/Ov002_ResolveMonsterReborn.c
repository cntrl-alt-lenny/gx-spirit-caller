/* Ov002_ResolveMonsterReborn: bail if Ov002_CountActiveCards(0x12FB) is positive, else run
 * Ov002_TrySummonSingleGraveTarget(effect). */
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveMonsterReborn(Ov002Effect *effect) {
    if (Ov002_CountActiveCards(0x12FB) > 0) {
        return 0;
    }
    Ov002_TrySummonSingleGraveTarget(effect);
    return 0;
}
