#include "../game/ov002_summon.h"
#include "../game/ov002_summon_materials.h"

int Ov002_HasRequiredSummonMonster(int player, int cardId) {
    int side, slot;

    SUMMON.player = player;
    SUMMON.card = cardId;
    SUMMON.specialSummon = 1;
    SUMMON.count = 0;

    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_FilterRequiredSummonMonster(side, slot, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
