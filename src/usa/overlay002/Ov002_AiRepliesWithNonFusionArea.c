#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

u32 Ov002_AiRepliesWithNonFusionArea(Ov002Effect *effect, Ov002Effect *previous) {
    switch (previous->id) {
    case POLYMERIZATION:
    case 0x1303:
    case FUSION_GATE:
    case POWER_BOND:
    case MIRACLE_FUSION:
    case DRAGONS_MIRROR:
    case VEHICROID_CONNECTION_ZONE:
    case FUTURE_FUSION:
    case OVERLOAD_FUSION:
        return 1;
    default:
        return 0;
    }
}
