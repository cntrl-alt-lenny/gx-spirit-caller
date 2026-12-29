#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_GetSpecialSummonTributeCount(int cardId) {
    switch (cardId) {
    case 0x17c6:
        return 2;
    case RAVIEL_LORD_OF_PHANTASMS:
        return 3;
    case 0x1a65:
        return 3;
    }
    return 1;
}
