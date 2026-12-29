#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiRepliesWithMagicalDimension(Ov002Effect *effect) {
    if (Ov002_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiFindPreferredTribute(effect->player, 0) < 0) {
        return 0;
    }
    return Ov002_CountInHandAtOrAboveLevel(effect->player, 4) != 0;
}
