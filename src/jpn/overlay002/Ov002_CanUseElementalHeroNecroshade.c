#include "../game/ov002_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanUseElementalHeroNecroshade(int player, int copy) {
    if (Ov002_CountFreeMonsterZones(player) != 0 && Ov002_GetHandCardLevel(player, copy) >= 5 &&
            Ov002_CountUnusedInGraveWithoutPlayerEffect(player, ELEMENTAL_HERO_NECROSHADE) != 0) {
        return 1;
    }
    return 0;
}
