#include "../game/ov002_summon.h"
#include "../game/ov002_summon_materials.h"

int Ov002_HasSpecialSummonTribute(int summoner, int cardId) {
    int player;
    int slot;
    int offset = 0;
    Ov002Selection *choice = &SUMMON;

    choice->player = summoner;
    choice->card = cardId;
    choice->specialSummon = 1;
    choice->count = 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_FilterSpecialSummonTribute(player, slot, offset) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
