#include "../game/ov002_ai.h"

extern void Ov002_ComputeFaceUpCardStats(int player, int slot, int *stats);
extern void Ov002_AiEstimateCardStats(int player, int slot, int *stats);

int Ov002_AiGetBestMonsterStat(int viewer, int player, int skipSlot, int useAttack,
        int useDefence) {
    int slot;
    int best;
    Ov002Slot *cursor;
    int stats[AI_STAT_WORDS];

    cursor = DUEL.players[player & 1].slots;
    best = -1;
    for (slot = 0; slot < MONSTER_SLOTS; slot++, cursor++) {
        if (slot != skipSlot && cursor->card.id != 0) {
            int value = 0;
            if (viewer == player) {
                Ov002_ComputeFaceUpCardStats(player, slot, stats);
            } else {
                Ov002_AiEstimateCardStats(player, slot, stats);
            }
            if (useAttack != 0) {
                value = stats[AI_STAT_ATTACK];
                if (value < 0) {
                    value = 0;
                }
            }
            if (useDefence != 0) {
                if (value <= stats[AI_STAT_DEFENCE]) {
                    value = stats[AI_STAT_DEFENCE];
                }
            }
            if (value > best) {
                best = value;
            }
        }
    }
    return best;
}
