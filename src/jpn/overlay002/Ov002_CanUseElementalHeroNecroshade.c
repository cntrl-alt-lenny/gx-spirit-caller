#include "../game/ov002_summon.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CountUnusedInGraveWithoutPlayerEffect(int player, int cardId);

int Ov002_CanUseElementalHeroNecroshade(int player, int copy) {
    if (Ov002_CountFreeMonsterZones(player) != 0 && Ov002_GetHandCardLevel(player, copy) >= 5 &&
            Ov002_CountUnusedInGraveWithoutPlayerEffect(player, ELEMENTAL_HERO_NECROSHADE) != 0) {
        return 1;
    }
    return 0;
}
