#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiIsGraveBenefitCard(int id) {
    switch (id) {
    case SANGAN:
    case AXE_OF_DESPAIR:
    case BLACK_PENDANT:
    case HORN_OF_LIGHT:
    case HORN_OF_THE_UNICORN:
    case MALEVOLENT_NUZZLER:
    case 0x1174:
    case 0x1185:
    case WITCH_OF_THE_BLACK_FOREST:
    case SWORD_OF_DEEP_SEATED:
    case THE_UNHAPPY_MAIDEN:
    case GIANT_RAT:
    case UFO_TURTLE:
    case GIANT_GERM:
    case NIMBLE_MOMONGA:
    case 0x133b:
    case SHINING_ANGEL:
    case MOTHER_GRIZZLY:
    case FLYING_KAMAKIRI_1:
    case MYSTIC_TOMATO:
    case REVIVAL_JAM:
    case ARCHFIEND_OF_GILFER:
    case 0x13e9:
    case 0x1435:
    case DANDYLION:
        return 1;
    default:
        return 0;
    }
}
