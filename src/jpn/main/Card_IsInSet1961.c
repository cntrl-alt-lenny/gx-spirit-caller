#include "game/ov002_ai_cards.h"
#include "../game/card_tests.h"

int Card_IsInSet1961(int card) {
    switch (card) {
    case 0x1961:
    case 0x1965:
    case 0x1966:
    case 0x1967:
    case 0x1968:
    case 0x1969:
    case 0x196a:
    case DARK_WORLD_LIGHTNING:
    case 0x1973:
    case 0x1b3d:
    case 0x1b3e:
    case 0x1b3f:
    case 0x1b5a:
        return 1;
    }
    return 0;
}
