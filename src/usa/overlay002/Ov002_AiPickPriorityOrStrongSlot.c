#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_CanAttack(int player, int slot, int mode);
extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);
extern int Ov002_AiPickMaskedMonsterByStats(int player, unsigned int mask, int attackOrder,
        int defenceOrder);
extern int Ov002_AiPickBackRowTarget(int player, u32 mask);

#define SLOT_BIT(player, slot) (1u << ((slot) + ((player) << 4)))

/* Picks one of the player's slots in the mask. In order: a card with flag 8 that has priority; in
 * their own Battle Phase the attacker picked by stats, if its ATK is at least the other player's Life
 * Points; a monster by its stats; the back row. Cards with priority are compared in random order. */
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
        /* The slot starts 0x30 bytes after this address, so 0x40 is its flags word. */
        entry = (char *)&DUEL + (player & 1) * sizeof(Ov002Player) + slot * sizeof(Ov002Slot);
        if ((*(u32 *)(entry + 0x40) >> 8) & 1) {
            if (Ov002_AiIsPriorityCard(((Ov002Slot *)(entry + 0x30))->card.id, excludeConditional)) {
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
