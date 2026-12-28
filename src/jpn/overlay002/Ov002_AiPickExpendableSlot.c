#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetSlotController(int player, int slot, int keptOnly);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);
extern int Ov002_AiPickMaskedMonsterByStats(int player, unsigned int mask, int attackOrder,
        int defenceOrder);
extern int Ov002_AiPickRandomSlot(int player, unsigned int mask);

int Ov002_AiPickExpendableSlot(int player, u32 mask, int limitTo1400) {
    int candidates[FIELD_SLOT + 1];
    int stats[AI_STAT_WORDS];
    u32 excluded = 0;
    int baseShift = player << 4;
    int slot;
    u32 handIndex;
    int i, shift, j, swap, id, result;
    int candidate;
    int count = 0;

    i = 0;
    shift = baseShift;
    for (; i <= FIELD_SLOT; i++) {
        if (mask & (1 << shift)) {
            candidates[count] = i;
            count++;
        }
        shift++;
    }
    /* Shuffle first so equal choices do not favour a particular slot. */
    for (i = count - 1; i > 0; i--) {
        j = Ov002_Random(i + 1);
        swap = candidates[i];
        candidates[i] = candidates[j];
        candidates[j] = swap;
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (player != Ov002_GetSlotController(player, slot, 1)) {
            return slot;
        }
    }
    for (candidate = 0; candidate < count; candidate++) {
        slot = candidates[candidate];
        if (!((DUEL.players[player & 1].slots[slot].flags >> 6) & 1)) {
            switch (Ov002_GetSlotCardId(player, slot)) {
            case 0x1521:
            case DOUBLE_COSTON:
            case 0x17e8:
            case 0x17e9:
            case 0x1873:
            case 0x1874:
                for (handIndex = 0; handIndex < DUEL.players[player & 1].handCount; handIndex++) {
                    id = DUEL.players[player & 1].hand[handIndex].id;
                    if ((int)Card_GetLevel(id) >= 7 && !Card_IsSpecialSummonOnly(id)) {
                        id = Card_GetAttribute(id);
                        if ((u32)id == Card_GetAttribute(Ov002_GetSlotCardId(player, slot))) {
                            return slot;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        switch (DUEL.players[player & 1].slots[slot].card.id) {
        case SANGAN:
        case WITCH_OF_THE_BLACK_FOREST:
        case ZOLGA:
        case GRANADORA:
        case 0x1a8e:
            return slot;
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (Ov002_CountEnabledSlotLinksById(player, slot, EKIBYO_DRAKMORD)) {
            return slot;
        }
        if (Ov002_CountEnabledSlotLinksById(player, slot, BLAST_SPHERE)) {
            return slot;
        }
        if (Ov002_CountEnabledSlotLinksById(player, slot, MASK_OF_THE_ACCURSED)) {
            return slot;
        }
        if (Ov002_CountEnabledSlotLinksById(player, slot, NIGHTMARE_WHEEL)) {
            return slot;
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (Ov002_AiIsPriorityCard(DUEL.players[player & 1].slots[slot].card.id, 0)) {
            excluded |= 1 << (slot + baseShift);
        }
    }
    result = Ov002_AiPickMaskedMonsterByStats(player, mask ^ excluded, -1, -1);
    if (limitTo1400) {
        if (result >= 0) {
            Ov002_AiGetMonsterStats(player, result, stats);
            if ((stats[AI_STAT_ATTACK] > stats[AI_STAT_DEFENCE] ? stats[AI_STAT_ATTACK] :
                    stats[AI_STAT_DEFENCE]) <= 1400) {
                return result;
            }
        }
        return -1;
    }
    if (result < 0) {
        result = Ov002_AiPickRandomSlot(player, mask);
    }
    return result;
}
