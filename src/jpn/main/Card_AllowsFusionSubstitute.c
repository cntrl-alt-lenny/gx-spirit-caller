#include "game/ov002_decision_cards.h"
#include "../game/card_rules.h"

int Card_AllowsFusionSubstitute(int x) {
    switch (x) {
    case 0x14b6:
    case 0x14c7:
    case FIEND_SKULL_DRAGON:
    case 0x157e:
    case UFOROID_FIGHTER:
    case CYBER_TWIN_DRAGON:
    case CYBER_END_DRAGON:
    case 0x1936:
    case CYBER_BLADER:
    case 0x19d6:
    case SUPER_VEHICROID_JUMBO_DRILL:
    case 0x1ac8:
        return 0;
    default:
        return 1;
    }
}
