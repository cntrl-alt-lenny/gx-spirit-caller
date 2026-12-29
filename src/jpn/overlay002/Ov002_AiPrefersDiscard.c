#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiPrefersDiscard(int id, int mode, int includeOptional) {
    switch (id) {
    case 0x1175:
    case 0x11bc:
    case DESPAIR_FROM_THE_DARK:
    case 0x1655:
    case 0x1793:
    case 0x1794:
    case 0x1799:
        if (mode == 0 && includeOptional != 0) {
            return 1;
        }
        return 0;
    case SKULL_MARK_LADYBUG:
    case ARCHFIEND_OF_GILFER:
    case MAKYURA_THE_DESTRUCTOR:
    case MANTICORE_OF_DARKNESS:
    case 0x17c5:
    case OJAMAGIC:
    case ELEMENTAL_HERO_NECROSHADE:
    case DANDYLION:
    case 0x1aaa:
    case 0x1b2a:
        return 1;
    case 0x1965:
    case 0x1966:
    case 0x1968:
    case 0x1969:
        return mode == 0;
    default:
        return 0;
    }
}
