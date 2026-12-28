#include "../game/ov002_ai.h"
#include "game/ov002_core.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountMonsters(int player);
extern int Ov002_GetSlotAttack(int player, int slot);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);

int Ov002_AiCanBeatAttackerInDefense(Ov002Effect *effect) {
    int out[11];
    int limit;
    int i;

    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountMonsters(1 - effect->player) > 0) {
        limit = 0;
        for (i = 0; i < MONSTER_SLOTS; i++) {
            if (DUEL.players[effect->player & 1].slots[i].card.id && DUEL.players[effect->player &
                    1].slots[i].battlePosition == 0) {
                limit = limit > Ov002_GetSlotAttack(effect->player, i) ? limit :
                        Ov002_GetSlotAttack(effect->player, i);
            }
        }
        for (i = 0; i < MONSTER_SLOTS; i++) {
            if (DUEL.players[(1 - effect->player) & 1].slots[i].card.id && DUEL.players[(1 -
                    effect->player) & 1].slots[i].battlePosition == 0) {
                Ov002_ComputeCardStats(1 - effect->player, i, (Ov002CardStats *)out);
                if (out[5] >= limit && out[6] < limit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
