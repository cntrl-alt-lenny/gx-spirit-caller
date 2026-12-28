#include "../game/ov002_ai.h"

extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CountTributesForSummon(int player, int cardId, int checkNeededCard);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);

int Ov002_AiWantsOpponentForTribute(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    unsigned int i;

    if (Ov002_CountTributesForSummon(1 - effect->player, 0, 1) > 0) {
        if (!((DUEL.players[effect->player & 1].slots[PLAYER_EFFECTS].flags >> 17) & 1)) {
            i = 0;
            if (i < DUEL.players[effect->player & 1].handCount) {
                do {
                    unsigned int id = DUEL.players[effect->player & 1].hand[i].id;
                    if (Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0 &&
                            Ov002_CountFreeMonsterZones(effect->player) != 0) {
                        Ov002CardWord *entry = &DUEL.players[effect->player & 1].hand[i];
                        int n = Ov002_GetHandCardLevel(effect->player, entry->index * 2 +
                                entry->player);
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
    }
    return 0;
}
