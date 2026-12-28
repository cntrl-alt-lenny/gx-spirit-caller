#include "../game/ov002_ai.h"

extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);

/* The highest of the player's monsters: ATK in attack position, DEF in defence position. */
int Ov002_AiGetHighestPositionStat(int player) {
    int slot;
    int stat;
    int highest;
    int stats[AI_STAT_WORDS];

    highest = 0;
    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (SLOT(player, slot).card.id != 0) {
            Ov002_AiGetMonsterStats(player, slot, stats);
            if (SLOT(player, slot).battlePosition != 0) {
                stat = stats[AI_STAT_DEFENCE];
                highest = highest > stat ? highest : stat;
            } else {
                stat = stats[AI_STAT_ATTACK];
                highest = highest > stat ? highest : stat;
            }
        }
    }
    return highest;
}
