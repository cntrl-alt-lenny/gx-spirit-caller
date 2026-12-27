#include "../game/ov002_summon.h"

extern int Ov002_FilterSummonTribute(int player, int area, int offset);

int Ov002_HasAlternativeSummonTribute(int summoner, int cardId) {
    int player;
    int slot;

    SUMMON.player = summoner;
    SUMMON.card = cardId;
    SUMMON.savedCard = cardId;

    SUMMON.specialSummon = 0;
    SUMMON.count = 0;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_FilterSummonTribute(player, slot, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
