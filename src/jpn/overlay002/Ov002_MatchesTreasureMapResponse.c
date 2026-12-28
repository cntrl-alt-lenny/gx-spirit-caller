#include "../game/ov002_effect_steps.h"

int Ov002_MatchesTreasureMapResponse(Ov002Effect *self, int value) {
    int i;
    switch (self->id) {
    case 0x132e:
    case 0x14b4:
    case 0x1754:
    case 0x1a30:
        return 1;
    case 0x147e:
    case 0x1489:
    case 0x16ab:
    case 0x1727:
        for (i = 0; i < self->targetCount; i++) {
            if (value == Ov002_GetTargetCopy(self, i)) return 1;
        }
        break;
    case 0x1af0:
        break;
    }
    return 0;
}
