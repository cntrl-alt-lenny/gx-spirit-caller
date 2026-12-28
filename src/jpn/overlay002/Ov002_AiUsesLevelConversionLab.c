#include "../game/ov002_ai.h"

extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_GetHandCardLevel(int side, int copy);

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
