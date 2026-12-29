#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesTribeInfectingVirus(Ov002Effect *effect) {
    if (Ov002_AiHasDiscardCandidate(effect->player)) {
        return Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
    }
    return 0;
}
