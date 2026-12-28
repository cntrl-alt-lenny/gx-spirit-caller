#include "../game/ov002_ai.h"
#include "game/ov002_core.h"
#include "game/ov002_ai_cards.h"

extern unsigned int Ov002_AiGetTributeMask(int player, int forSummon);
extern int Ov002_AiPickPreferredTributeFromMask(int player, int forSummon, u32 mask);
extern int Ov002_AiPickFallbackTributeFromMask(int player, int forSummon, u32 mask);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Card_GetAttack(int id);

int Ov002_AiPickNextTribute(int player, int cardId, int mode, int chosenCount, u16 *chosen) {
    int stats[AI_STAT_WORDS];
    int forSummon = mode == 0;
    unsigned int mask = Ov002_AiGetTributeMask(player, forSummon);
    int i;
    int candidate;

    for (i = 0; i < chosenCount; i++) {
        int packed = chosen[i];
        mask &= ~(1u << ((u8)(packed >> 8) + (u8)packed * AI_MASK_SHIFT));
    }
    candidate = Ov002_AiPickPreferredTributeFromMask(player, forSummon, mask);
    if (candidate != -1) {
        return candidate;
    }
    candidate = Ov002_AiPickFallbackTributeFromMask(player, forSummon, mask);
    if (candidate != -1) {
        Ov002_ComputeCardStats((u8)candidate, (u8)((u16)candidate >> 8),
                (Ov002CardStats *)stats);
        if (cardId == THE_WINGED_DRAGON_OF_RA || cardId == 0x1654 || cardId == 0x1688) {
            if (stats[AI_STAT_BASE_ATTACK] > 0) {
                return candidate;
            }
        }
        if (stats[AI_STAT_LEVEL] < 6) {
            if (Card_GetAttack(cardId) > stats[AI_STAT_ATTACK]) {
                return candidate;
            }
        }
    }
    return -1;
}
