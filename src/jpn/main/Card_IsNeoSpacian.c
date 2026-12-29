/* Card_IsNeoSpacian — contiguous-range membership via addls jump-table */
#include "game/ov002_ai_cards.h"
#include "../game/card_tests.h"

int Card_IsNeoSpacian(int card) {
    switch (card) {
    case NEO_SPACIAN_AQUA_DOLPHIN:
    case 0x1a71:
    case 0x1a72:
    case 0x1a73:
    case 0x1a74:
    case 0x1a75:
        return 1;
    }
    return 0;
}
