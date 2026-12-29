#include "../game/ov002_core.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

void Ov002_AiCacheBattleStats(int viewer) {
    int player, index;
    Ov002CardStats *base = &gOv002_AiState_BattleStats[0][0];

    AI_STATE.player = viewer;
    for (player = 0; player < 2; player++, base += MONSTER_SLOTS) {
        Ov002Slot *slot = DUEL.players[player & 1].slots;
        Ov002CardStats *entry;
        index = 0;
        entry = base;
        for (; index < MONSTER_SLOTS; index++, slot++, entry++) {
            if (slot->card.id) {
                Ov002_AiGetMonsterStats(player, index, (int *)entry);
            }
        }
    }
}
