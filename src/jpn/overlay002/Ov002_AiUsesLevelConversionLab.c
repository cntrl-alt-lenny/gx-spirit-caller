#include "../game/ov002_ai.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

extern int Card_IsSpecialSummonOnly(int card);

int Ov002_AiUsesLevelConversionLab(Ov002Effect *effect) {
    unsigned int i;

    if (!((SLOT(effect->player, PLAYER_EFFECTS).flags >> PLAYER_SUMMON_USED_BIT) & 1)) {
        if (Ov002_CountFreeMonsterZones(effect->player) != 0) {
            i = 0;
            if (i < DUEL.players[effect->player & 1].handCount) {
                do {
                    unsigned int id = DUEL.players[effect->player & 1].hand[i].id;
                    if (Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0) {
                        Ov002CardWord *entry = &DUEL.players[effect->player & 1].hand[i];
                        if (Ov002_GetHandCardLevel(effect->player, COPY_AT(entry)) >= 7) {
                            return 1;
                        }
                    }
                    i++;
                } while (i < DUEL.players[effect->player & 1].handCount);
            }
        }
    }
    return 0;
}
