#include "../game/ov002_ai.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_AiGetMonsterStats(int player, int slot, int stats);

int Ov002_AiPickStrongestByPosition(int player, unsigned int mask, int position) {
    int candidates[FIELD_SLOT + 1];
    int stats[AI_STAT_WORDS];
    int bestScore = -1;
    int bestSlot = -1;
    int i, shift, j, swap, slot, score;
    int count = 0;
    Ov002Player *row;

    shift = player << 4;
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (mask & (1 << shift)) {
            candidates[count] = i;
            count++;
        }
        shift++;
    }
    for (i = count - 1; i > 0; i--) {
        j = Ov002_Random(i + 1);
        swap = candidates[i];
        candidates[i] = candidates[j];
        candidates[j] = swap;
    }
    i = 0;
    if (count > 0) {
        row = &DUEL.players[player & 1];
        do {
            slot = candidates[i];
            if (position < 0 || position == row->slots[slot].battlePosition) {
                Ov002_AiGetMonsterStats(player, slot, (int)stats);
                score = row->slots[slot].battlePosition != 0 ? stats[AI_STAT_DEFENCE] :
                        stats[AI_STAT_ATTACK];
                if (bestScore < 0 || score > bestScore) {
                    bestSlot = slot;
                    bestScore = score;
                }
            }
            i++;
        } while (i < count);
    }
    return bestSlot;
}
