#include "../game/ov002_effect.h"
#include "game/card_ids.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateRecoverFusionMaterial(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_FindLastInGraveByName(effect->player, POLYMERIZATION) < 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, previous);
}
