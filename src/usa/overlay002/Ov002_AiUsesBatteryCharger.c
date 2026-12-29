#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesBatteryCharger(Ov002Effect *effect) {
    if (Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0)) {
        return Ov002_AiHasCardInHandOrField(effect->player, INFERNO_RECKLESS_SUMMON) > 0;
    }
    return 0;
}
