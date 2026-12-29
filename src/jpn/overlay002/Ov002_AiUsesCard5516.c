#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesCard5516(Ov002Effect *effect) {
    int side = effect->player;
    int n = Ov002_CountFittingSlots(effect);

    if (DUEL.players[(1 - side) & 1].lifePoints <= n * 700) {
        return 1;
    }
    if (Ov002_CountMonsters(side) > 1) {
        if (Ov002_AiFindPreferredTribute(effect->player, 0) >= 0) {
            return 1;
        }
    }
    return 0;
}
