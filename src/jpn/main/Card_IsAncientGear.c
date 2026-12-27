#include "game/card_ids.h"

int Card_IsAncientGear(int id) {
    switch (id) {
    case ANCIENT_GEAR_GOLEM:
    case 6316:
    case ANCIENT_GEAR_SOLDIER:
    case 6570:
    case 6573:
    case 6574:
    case ANCIENT_GEAR_CASTLE:
    case 6587:
    case ANCIENT_GEAR_ENGINEER:
    case 6842:
    case 6843:
    case ANCIENT_GEAR_FIST:
    case 6932:
    case 6933:
    case 6935:
        return 1;
    }
    return 0;
}
