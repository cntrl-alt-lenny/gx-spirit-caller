#include "game/ov002_ai_filter.h"
#include "../game/ov002_ai.h"

extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_AiAcceptAnyCostDownDiscard(int player, int area, int index);
extern int Ov002_AiPickDiscard(int player, Ov002AiFilter filter, int flag, int excludeFallback);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);

int Ov002_AiUsesCostDown(Ov002Effect *effect) {
    int excluded;
    int i;

    if (!((DUEL.players[effect->player & 1].slots[PLAYER_EFFECTS].flags >> 17) & 1)) {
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
                    int n = Ov002_GetHandCardLevel(effect->player, entry->index * 2 + entry->player);
                    if (n >= 7) {
                        if (Ov002_AiFindPreferredTribute(effect->player, 1) >= 0) {
                            return 1;
                        }
                    } else if (n >= 5) {
                        return 1;
                    }
                }
                i++;
            } while (i < DUEL.players[effect->player & 1].handCount);
        }
    }
    return 0;
}
