#include "../game/ov002_ai.h"

extern unsigned int Ov002_Random(unsigned int upperBound);

/* Shuffle to break ties. A score of zero or less cannot win. */
int Ov002_AiPickSlotByScore(int player, unsigned int mask, int (*scoreSlot)(int, int)) {
    int candidates[FIELD_SLOT + 1];
    int i;
    int bestSlot;
    int bestScore;
    int slot;
    int score;
    int count = 0;
    int fieldSlot = 0;
    int shift = player * AI_MASK_SHIFT;

    for (; fieldSlot <= FIELD_SLOT; fieldSlot++, shift++) {
        if (mask & (1u << shift)) {
            candidates[count] = fieldSlot;
            count++;
        }
    }
    for (i = count - 1; i > 0; i--) {
        int randomIndex = (int)Ov002_Random((unsigned int)(i + 1));
        int temp = candidates[i];
        candidates[i] = candidates[randomIndex];
        candidates[randomIndex] = temp;
    }
    bestSlot = -1;
    bestScore = 0;
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        score = scoreSlot(player, slot);
        if (score > bestScore) {
            bestScore = score;
            bestSlot = slot;
        }
    }
    return bestSlot;
}
