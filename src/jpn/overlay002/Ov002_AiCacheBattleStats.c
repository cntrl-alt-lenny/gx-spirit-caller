#include "../game/ov002_ai.h"

typedef struct { int words[AI_STAT_WORDS]; } CachedStats;
extern CachedStats gOv002_AiState_BattleStats[2][MONSTER_SLOTS];

extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);

void Ov002_AiCacheBattleStats(int viewer) {
    int player, index;
    CachedStats *base = &gOv002_AiState_BattleStats[0][0];

    AI_STATE.player = viewer;
    for (player = 0; player < 2; player++, base += MONSTER_SLOTS) {
        Ov002Slot *slot = DUEL.players[player & 1].slots;
        CachedStats *entry;
        index = 0;
        entry = base;
        for (; index < MONSTER_SLOTS; index++, slot++, entry++) {
            if (slot->card.id) {
                Ov002_AiGetMonsterStats(player, index, entry->words);
            }
        }
    }
}
