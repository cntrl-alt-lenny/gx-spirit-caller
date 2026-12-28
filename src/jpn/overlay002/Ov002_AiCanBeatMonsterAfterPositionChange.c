#include "../game/ov002_ai.h"
#include "game/ov002_core.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);

int Ov002_AiCanBeatMonsterAfterPositionChange(Ov002Effect *effect) {
    int out[11];
    int limit = 0;
    int i;

    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (DUEL.players[effect->player & 1].slots[i].card.id != 0 && DUEL.players[effect->player &
                1].slots[i].battlePosition == 0) {
            limit = limit > Ov002_GetSlotAttack(effect->player, i) ? limit :
                    Ov002_GetSlotAttack(effect->player, i);
        }
    }
    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (Ov002_EffectFitsSlot(effect, 1 - effect->player, i) != 0) {
            Ov002_ComputeCardStats(1 - effect->player, i, (Ov002CardStats *)out);
            if (DUEL.players[(1 - effect->player) & 1].slots[i].battlePosition == 0) {
                if (out[5] >= limit && out[6] < limit) {
                    return 1;
                }
            } else {
                if (out[6] >= limit && out[5] < limit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
