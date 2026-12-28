#include "../game/ov002_ai.h"
#include "game/ov002_core.h"

extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);

int Ov002_AiUsesWindstormOfEtaqua(Ov002Effect *effect) {
    int out[11];
    int limit;
    int unused;
    int i;

    Ov002_AiGetHighestAttackAndDefense(effect->player, &limit, &unused, 1);
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        int side = 1 - effect->player;
        if (DUEL.players[side & 1].slots[i].card.id != 0 && DUEL.players[side &
                1].slots[i].faceUp != 0) {
            Ov002_ComputeCardStats(side, i, (Ov002CardStats *)out);
            if (DUEL.players[(1 - effect->player) & 1].slots[i].battlePosition != 0) {
                if (out[6] > limit && out[5] < limit) {
                    return 1;
                }
            } else {
                if (out[5] > limit && out[6] < limit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
