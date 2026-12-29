#include "game/ov002_ai_cards.h"
#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsAncientGear(int id) {
    switch (id) {
    case ANCIENT_GEAR_GOLEM:
    case 6316:
    case ANCIENT_GEAR_SOLDIER:
    case 6570:
    case ANCIENT_GEAR_FACTORY:
    case ANCIENT_GEAR_DRILL:
    case ANCIENT_GEAR_CASTLE:
    case 6587:
    case ANCIENT_GEAR_ENGINEER:
    case ANCIENT_GEAR_TANK:
    case ANCIENT_GEAR_EXPLOSIVE:
    case ANCIENT_GEAR_FIST:
    case 6932:
    case 6933:
    case ANCIENT_GEAR_WORKSHOP:
        return 1;
    }
    return 0;
}
