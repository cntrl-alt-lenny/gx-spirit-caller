#include "game/ov002_decision_cards.h"
#include "../game/ov002_target_slot.h"

int Ov002_IsDoubleSnareTargetId(int id)
{
    switch (id) {
    case JINZO:
    case ROYAL_DECREE:
    case 0x14c7:
    case TYRANT_DRAGON:
    case FIEND_SKULL_DRAGON:
    case THE_DRAGONS_BEAD:
    case 0x1529:
    case 0x1534:
    case NECROVALLEY:
    case 0x172e:
    case 0x1760:
    case 0x17b9:
    case BLUE_EYES_SHINING_DRAGON:
    case 0x17c6:
    case 0x183a:
    case 0x1936:
    case CYBER_BLADER:
    case 0x19c6:
    case 0x1a07:
    case 0x1a1d:
    case 0x1a24:
    case ANCIENT_GEAR_ENGINEER:
        return 1;
    default:
        return 0;
    }
}
