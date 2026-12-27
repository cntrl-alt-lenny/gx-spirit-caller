#include "game/card_ids.h"

int Card_IsElementalHero(int id) {
    switch (id) {
    case ELEMENTAL_HERO_AVIAN:
    case 6311:
    case 6312:
    case 6313:
    case ELEMENTAL_HERO_FLAME_WINGMAN:
    case 6345:
    case ELEMENTAL_HERO_BUBBLEMAN:
    case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
    case 6477:
    case 6478:
    case 6486:
    case 6487:
    case ELEMENTAL_HERO_WILDEDGE:
    case ELEMENTAL_HERO_NECROSHADE:
    case 6529:
    case ELEMENTAL_HERO_STEAM_HEALER:
    case ELEMENTAL_HERO_NEO_BUBBLEMAN:
    case ELEMENTAL_HERO_ERIKSHIELER:
    case 6643:
    case 6644:
    case 6653:
    case 6655:
    case 6656:
    case 6657:
    case 6733:
    case 6765:
    case ELEMENTAL_HERO_AQUA_NEOS:
    case 6767:
    case ELEMENTAL_HERO_AIRMAN:
    case 6988:
    case 6989:
    case 6990:
        return 1;
    }
    return 0;
}
