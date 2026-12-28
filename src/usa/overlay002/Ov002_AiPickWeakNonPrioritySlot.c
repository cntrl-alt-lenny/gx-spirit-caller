#include "../game/ov002_ai.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);
extern int Ov002_AiPickMaskedMonsterByStats(int player, unsigned int mask, int attackOrder,
        int defenceOrder);
extern int Ov002_AiPickRandomSlot(int player, unsigned int mask);

int Ov002_AiPickWeakNonPrioritySlot(int player, unsigned int mask) {
    int candidates[FIELD_SLOT + 1];
    int i;
    unsigned int rejected = 0;
    int slot;
    int count = 0;
    int shift;

    i = 0;
    shift = player * AI_MASK_SHIFT;
    for (; i <= FIELD_SLOT; i++, shift++) {
        if (mask & (1u << shift)) {
            candidates[count] = i;
            count++;
        }
    }
    for (i = count - 1; i > 0; i--) {
        int other = Ov002_Random(i + 1);
        int temp = candidates[i];
        candidates[i] = candidates[other];
        candidates[other] = temp;
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        unsigned int card = SLOT(player, slot).card.id;
        if (Ov002_AiIsPriorityCard(card, 0)) {
            rejected |= 1u << (slot + player * AI_MASK_SHIFT);
        }
    }
    {
        int result = Ov002_AiPickMaskedMonsterByStats(player, mask ^ rejected, -1, -1);
        if (result >= 0) {
            return result;
        }
    }
    return Ov002_AiPickRandomSlot(player, mask);
}
