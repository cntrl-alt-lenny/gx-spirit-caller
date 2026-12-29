#include "game/ov002_ai_filter.h"
#include "../game/ov002_ai.h"
#include "../game/card_text.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

extern int Card_IsSpecialSummonOnly(int card);

int Ov002_AiUsesCostDown(Ov002Effect *effect) {
    int excluded;
    int i;

    if (!((SLOT(effect->player, PLAYER_EFFECTS).flags >> PLAYER_SUMMON_USED_BIT) & 1)) {
        excluded = Ov002_AiPickDiscard(effect->player, Ov002_AiAcceptAnyCostDownDiscard, 1, 1);
        if (excluded < 0) {
            return 0;
        }
        i = 0;
        if (i < DUEL.players[effect->player & 1].handCount) {
            do {
                int id = DUEL.players[effect->player & 1].hand[i].id;
                if (i != excluded && Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0 &&
                        Ov002_CountFreeMonsterZones(effect->player) != 0) {
                    Ov002CardWord *entry = &DUEL.players[effect->player & 1].hand[i];
                    int level = Ov002_GetHandCardLevel(effect->player, COPY_AT(entry));
                    if (level >= 7) {
                        if (Ov002_AiFindPreferredTribute(effect->player, 1) >= 0) {
                            return 1;
                        }
                    } else if (level >= 5) {
                        return 1;
                    }
                }
                i++;
            } while (i < DUEL.players[effect->player & 1].handCount);
        }
    }
    return 0;
}
