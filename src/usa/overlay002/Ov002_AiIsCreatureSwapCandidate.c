#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

int Ov002_AiIsCreatureSwapCandidate(int cardId) {
    switch (cardId) {
    case 0x156d:
    case 0x14ab:
    case BIRDFACE:
    case GIANT_RAT:
    case UFO_TURTLE:
    case GIANT_GERM:
    case NIMBLE_MOMONGA:
    case SHINING_ANGEL:
    case MOTHER_GRIZZLY:
    case FLYING_KAMAKIRI_1:
    case MYSTIC_TOMATO:
    case KRYUEL:
    case REVIVAL_JAM:
    case AGIDO:
    case 0x14dd:
    case 0x14e7:
    case PYRAMID_TURTLE:
    case NEWDORIA:
    case 0x1867:
    case 0x17d6:
    case 0x1591:
    case 0x17c3:
    case 0x17e5:
    case MASKED_DRAGON:
    case 0x1939:
    case 0x18b7:
    case WROUGHTWEILER:
    case 0x196a:
    case 0x19c5:
        return 1;
    default:
        return 0;
    }
}
