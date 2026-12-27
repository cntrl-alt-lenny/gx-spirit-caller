#include "../game/ov002_chain.h"

int Ov002_ShouldShowChainActivation(Ov002Effect *link) {
    switch (link->id) {
    case 0x1445:
    case 0x17c9:
    case WATAPON:
    case FOREST_GUARD_GREEN_BABOON:
    case 0x190a:
    case 0x197d:
    case 0x1a28:
        if (link->category == 2) {
            return 0;
        }
        return 1;
    case 0x1174:
    case 0x133b:
        return 0;
    case 0x1a90:
        if (link->category == 2) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}
