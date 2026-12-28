/* Ov002_ResolveMonsterReborn: bail if Ov002_CountActiveCards(0x12FB) is positive, else run
 * Ov002_TrySummonSingleGraveTarget(effect). */
#include "../game/ov002_effect.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_TrySummonSingleGraveTarget(Ov002Effect *effect);

int Ov002_ResolveMonsterReborn(Ov002Effect *effect) {
    if (Ov002_CountActiveCards(0x12FB) > 0)
        return 0;
    Ov002_TrySummonSingleGraveTarget(effect);
    return 0;
}
