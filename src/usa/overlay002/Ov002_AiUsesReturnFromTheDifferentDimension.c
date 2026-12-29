#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

/* Used below 6000 Life Points while the opponent has no monster, if Ov002_AiUsesMassSummonFromRemoved also
 * agrees. */
int Ov002_AiUsesReturnFromTheDifferentDimension(Ov002Effect *effect, Ov002Effect *previous) {
    int player = effect->player;

    if (DUEL.players[player & 1].lifePoints >= 6000) {
        return 0;
    }
    if (Ov002_CountMonsters(1 - player) != 0) {
        return 0;
    }
    return Ov002_AiUsesMassSummonFromRemoved(effect, previous);
}
