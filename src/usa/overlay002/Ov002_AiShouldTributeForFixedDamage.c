#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiShouldTributeForFixedDamage(Ov002Effect *effect) {
    int player = effect->player;

    if (DUEL.players[(1 - player) & 1].lifePoints <= Ov002_CountMonsters(player) * 500) {
        return 1;
    }
    if (Ov002_CountMonsters(player) > 1) {
        if (Ov002_AiFindPreferredTribute(effect->player, 0) >= 0) {
            return 1;
        }
    }
    return 0;
}
