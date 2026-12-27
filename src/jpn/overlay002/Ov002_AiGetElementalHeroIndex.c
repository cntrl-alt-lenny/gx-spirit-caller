#include "../game/ov002_ai.h"
#include "game/ov002_hero_index.h"
#include "game/ov002_decision_cards.h"

int Ov002_AiGetElementalHeroIndex(int cardId) {
    switch (cardId) {
    case ELEMENTAL_HERO_AVIAN:
        return HERO_AVIAN;
    case ELEMENTAL_HERO_BURSTINATRIX:
        return HERO_BURSTINATRIX;
    case ELEMENTAL_HERO_CLAYMAN:
        return HERO_CLAYMAN;
    case ELEMENTAL_HERO_SPARKMAN:
        return HERO_SPARKMAN;
    case ELEMENTAL_HERO_BUBBLEMAN:
        return HERO_BUBBLEMAN;
    case ELEMENTAL_HERO_BLADEDGE:
        return HERO_BLADEDGE;
    case ELEMENTAL_HERO_WILDHEART:
        return HERO_WILDHEART;
    case ELEMENTAL_HERO_NECROSHADE:
        return HERO_NECROSHADE;
    }
    return 0;
}
