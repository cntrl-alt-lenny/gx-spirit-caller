#include "../game/ov002_summon.h"
#include "../game/ov002_summon_materials.h"

int Ov002_HasPairedSummonMaterials(int player, int cardId) {
    int slot;

    SUMMON.player = player;
    SUMMON.card = cardId;
    SUMMON.specialSummon = 1;
    SUMMON.count = 0;

    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
        if (Ov002_FilterPairedSummonMaterial(player, slot, 0) != 0) {
            return 1;
        }
    }
    return 0;
}
