#include "game/ov002_ai_cards.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"

int Ov002_MatchesTreasureMapResponse(Ov002Effect *self, int value) {
    int i;
    switch (self->id) {
    case GIANT_TRUNADE:
    case BYSER_SHOCK:
    case 0x1754:
    case 0x1a30:
        return 1;
    case SPIRITUALISM:
    case 0x1489:
    case 0x16ab:
    case ABYSS_SOLDIER:
        for (i = 0; i < self->targetCount; i++) {
            if (value == Ov002_GetTargetCopy(self, i)) {
                return 1;
            }
        }
        break;
    case 0x1af0:
        break;
    }
    return 0;
}
