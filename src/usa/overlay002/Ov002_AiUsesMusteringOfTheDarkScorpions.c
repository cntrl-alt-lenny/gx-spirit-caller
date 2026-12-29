#include "../game/ov002_ai.h"
#include "../game/card_text.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsDarkScorpion(int id);

int Ov002_AiUsesMusteringOfTheDarkScorpions(Ov002Effect *effect) {
    u32 i;
    u32 id;

    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_FindFreeSpellZone(effect->player) == 0) {
        return 0;
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            id = DUEL.players[effect->player & 1].hand[i].id;
            if (Card_IsMonster(id) != 0 && Card_IsDarkScorpion(id) != 0) {
                return 1;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    return 0;
}
