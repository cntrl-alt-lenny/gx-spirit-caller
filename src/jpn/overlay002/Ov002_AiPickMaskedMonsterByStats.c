#include "../game/ov002_ai.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);

/* Shuffle first so tied scores favour a random candidate. */
int Ov002_AiPickMaskedMonsterByStats(int player, unsigned int mask, int attackOrder,
        int defenceOrder) {
    int candidates[FIELD_SLOT + 1];
    int stats[AI_STAT_WORDS];
    int bestValue = -1;
    int bestSlot = -1;
    int i, shift, j, temp, slot, value;
    int count = 0;

    shift = player << 4;
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (mask & (1u << shift)) {
            candidates[count] = i;
            count++;
        }
        shift++;
    }
    for (i = count - 1; i > 0; i--) {
        j = Ov002_Random(i + 1);
        temp = candidates[i];
        candidates[i] = candidates[j];
        candidates[j] = temp;
    }
    i = 0;
    if (count > 0) {
        do {
            slot = candidates[i];
            value = 0;
            Ov002_AiGetMonsterStats(player, slot, stats);
            if (attackOrder && defenceOrder) {
                value = stats[AI_STAT_ATTACK] > stats[AI_STAT_DEFENCE] ? stats[AI_STAT_ATTACK] :
                        stats[AI_STAT_DEFENCE];
            } else if (attackOrder) {
                value = stats[AI_STAT_ATTACK];
            } else if (defenceOrder) {
                value = stats[AI_STAT_DEFENCE];
            }
            if (bestValue < 0) {
                bestSlot = slot;
                bestValue = value;
            } else {
                int better = 0;
                if (attackOrder > 0 && value > bestValue) {
                    better = 1;
                }
                if (attackOrder < 0 && value < bestValue) {
                    better = 1;
                }
                if (defenceOrder > 0 && value > bestValue) {
                    better = 1;
                }
                if (defenceOrder < 0 && value < bestValue) {
                    better = 1;
                }
                if (better) {
                    if (attackOrder > 0) {
                        bestValue = value > bestValue ? value : bestValue;
                    }
                    if (attackOrder < 0) {
                        bestValue = value < bestValue ? value : bestValue;
                    }
                    if (defenceOrder > 0) {
                        bestValue = value > bestValue ? value : bestValue;
                    }
                    bestSlot = slot;
                    if (defenceOrder < 0) {
                        bestValue = value < bestValue ? value : bestValue;
                    }
                }
            }
            i++;
        } while (i < count);
    }
    return bestSlot;
}
