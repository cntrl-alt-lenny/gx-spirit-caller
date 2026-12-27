#include "../game/ov002_summon.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int func_ov002_021c37e4(int side, int copy);
extern int Ov002_CountUnusedInGraveWithoutPlayerEffect(int player, int id);

int Ov002_CanUseElementalHeroNecroshade(int player, int copy) {
    if (Ov002_CountFreeMonsterZones(player) != 0 && func_ov002_021c37e4(player, copy) >= 5 &&
            Ov002_CountUnusedInGraveWithoutPlayerEffect(player, ELEMENTAL_HERO_NECROSHADE) != 0) {
        return 1;
    }
    return 0;
}
