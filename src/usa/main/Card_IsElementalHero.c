#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsElementalHero(int id) {
    switch (id) {
    case ELEMENTAL_HERO_AVIAN:
    case ELEMENTAL_HERO_BURSTINATRIX:
    case ELEMENTAL_HERO_CLAYMAN:
    case ELEMENTAL_HERO_SPARKMAN:
    case ELEMENTAL_HERO_FLAME_WINGMAN:
    case ELEMENTAL_HERO_THUNDER_GIANT:
    case ELEMENTAL_HERO_BUBBLEMAN:
    case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
    case ELEMENTAL_HERO_BLADEDGE:
    case ELEMENTAL_HERO_WILDHEART:
    case ELEMENTAL_HERO_RAMPART_BLASTER:
    case ELEMENTAL_HERO_TEMPEST:
    case ELEMENTAL_HERO_WILDEDGE:
    case ELEMENTAL_HERO_NECROSHADE:
    case ELEMENTAL_HERO_MADBALLMAN:
    case ELEMENTAL_HERO_STEAM_HEALER:
    case ELEMENTAL_HERO_NEO_BUBBLEMAN:
    case ELEMENTAL_HERO_ERIKSHIELER:
    case 6643:
    case 6644:
    case ELEMENTAL_HERO_NEOS:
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
