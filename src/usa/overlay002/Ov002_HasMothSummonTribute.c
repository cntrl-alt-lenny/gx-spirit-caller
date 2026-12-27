#include "../game/ov002_summon.h"

extern int Ov002_FilterPetitMothTribute(int player, int area, int index);

int Ov002_HasMothSummonTribute(int summoner, int cardId) {
    int player;
    int slot;

    SUMMON.player = summoner;
    SUMMON.card = cardId;
    SUMMON.specialSummon = 1;
    SUMMON.count = 0;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_FilterPetitMothTribute(player, slot, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
