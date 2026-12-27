#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern int func_ov002_021be2a4(int, int, int);
extern void Ov002_AiGetMonsterStats(int player, int slot, int stats);
extern int func_ov002_02281494(int id, int excludeConditional);
extern int Ov002_AiPickMaskedMonsterByStats(int player, unsigned int mask, int attackOrder,
        int defenceOrder);
extern int Ov002_AiPickBackRowTarget(int player, unsigned int mask);

int func_ov002_0228ccb0(int player, unsigned int mask, int excludeConditional) {
    int candidates[FIELD_SLOT + 1];
    int stats[AI_STAT_WORDS];
    int i, shift, swap, slot;
    int count = 0;
    char *entry;
    unsigned int attackers;

    i = 0;
    for (; i <= FIELD_SLOT; i++) {
        if (mask & (1u << (i + (player << 4)))) {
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
        entry = (char *)&DUEL + (player & 1) * sizeof(Ov002Player) + slot * sizeof(Ov002Slot);
        if ((*(unsigned int *)(entry + 0x40) >> 8) & 1) {
            if (func_ov002_02281494(((Ov002Slot *)(entry + 0x30))->card.id, excludeConditional)) {
                return slot;
            }
        }
    }
    if (TURN.phase == BATTLE_PHASE && TURN.turnPlayer == player) {
        attackers = 0;
        for (i = 0; i <= FIELD_SLOT; i++) {
            if (mask & (1u << (i + (player << 4)))) {
                if (func_ov002_021be2a4(player, i, 1)) {
                    attackers |= 1u << (i + (player << 4));
                }
            }
        }
        slot = Ov002_AiPickMaskedMonsterByStats(player, attackers, 1, 0);
        if (slot >= 0) {
            Ov002_AiGetMonsterStats(player, slot, (int)stats);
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
