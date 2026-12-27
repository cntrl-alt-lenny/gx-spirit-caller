#include "../game/ov002_chain.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetIcon(int id);

int Ov002_ShouldSendToGraveAfterChain(Ov002Effect *link) {
    int icon;

    if (link->category != 0) {
        return 0;
    }
    if (link->sendToGrave != 0) {
        return 1;
    }
    if (Card_IsMonster(link->id) != 0) {
        return 0;
    }

    icon = Card_GetIcon(link->id);
    switch (icon) {
    case 2:
    case 3:
    case 4:
        return 0;
    default:
        break;
    }

    switch (link->id) {
    case COCOON_OF_EVOLUTION:
    case SWORDS_OF_REVEALING_LIGHT:
    case NIGHTMARE_S_STEELCAGE:
    case BIG_EVOLUTION_PILL:
        return 0;
    case KUNAI_WITH_CHAIN:
    case METALMORPH:
    case BLAST_WITH_CHAIN:
    case DIFFERENT_DIMENSION_CAPSULE:
    case HERO_RING:
    case D_SHIELD:
    case D_CHAIN:
        return link->effectNegated;
    default:
        return 1;
    }
}
