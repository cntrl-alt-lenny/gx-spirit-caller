#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_CanAttack(int player, int slot, int mode);
extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);
extern int Ov002_AiPickMaskedMonsterByStats(int player, unsigned int mask, int attackOrder,
        int defenceOrder);
extern int Ov002_AiPickBackRowTarget(int player, u32 mask);

#define SLOT_BIT(player, slot) (1u << ((slot) + ((player) << 4)))

/* Shuffle priority candidates first. Then try a legal attacker with ATK at least the opposing LP,
 * without estimating damage through a defender, before other monsters and the back row. */
int Ov002_AiPickPriorityOrStrongSlot(int player, unsigned int mask, int excludeConditional) {
    int candidates[FIELD_SLOT + 1];
    int stats[AI_STAT_WORDS];
    int i, shift, swap, slot;
    int count = 0;
    char *entry;
    unsigned int attackers;

    i = 0;
    for (; i <= FIELD_SLOT; i++) {
        if (mask & SLOT_BIT(player, i)) {
            candidates[count] = i;
            count++;
        }
    }
    for (shift = count - 1; shift > 0; shift--) {
        int random = Ov002_Random(shift + 1);
        swap = candidates[shift];
        candidates[shift] = candidates[random];
        candidates[random] = swap;
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        entry = ROW_BYTES(player) + slot * sizeof(Ov002Slot);
        if ((CURSOR_SLOT(entry).flags >> 8) & 1) {
            if (Ov002_AiIsPriorityCard(CURSOR_SLOT(entry).card.id, excludeConditional)) {
                return slot;
            }
        }
    }
    if (TURN.phase == BATTLE_PHASE && TURN.turnPlayer == player) {
        attackers = 0;
        for (i = 0; i <= FIELD_SLOT; i++) {
            if (mask & SLOT_BIT(player, i)) {
                if (Ov002_CanAttack(player, i, 1)) {
                    attackers |= SLOT_BIT(player, i);
                }
            }
        }
        slot = Ov002_AiPickMaskedMonsterByStats(player, attackers, 1, 0);
        if (slot >= 0) {
            Ov002_AiGetMonsterStats(player, slot, stats);
            if (stats[AI_STAT_ATTACK] >= DUEL.players[(1 - player) & 1].lifePoints) {
                return slot;
            }
        }
    }
    slot = Ov002_AiPickMaskedMonsterByStats(player, mask, 1, 1);
    if (slot >= 0) {
        return slot;
    }
    return Ov002_AiPickBackRowTarget(player, mask);
}
