#include "../game/ov002_ai.h"

extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);

static inline int max(int a, int b) {
    return a > b ? a : b;
}

void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly) {
    int stats[AI_STAT_WORDS];
    int slot;

    *attack = *defence = 0;
    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (SLOT(player, slot).card.id && (SLOT(player, slot).faceUp || !faceUpOnly)) {
            Ov002_AiGetMonsterStats(player, slot, stats);
            *attack = max(*attack, stats[AI_STAT_ATTACK]);
            *defence = max(*defence, stats[AI_STAT_DEFENCE]);
        }
    }
}
