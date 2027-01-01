#include "game/card_tests.h"
#include "game/card_data.h"
#include "game/card_kinds.h"

int Card_IsEffectMonster(int id) {
    switch (Card_GetKind(id)) {
    case CARD_KIND_EFFECT:
    case CARD_KIND_FUSION_EFFECT:
    case CARD_KIND_RITUAL_EFFECT:
    case CARD_KIND_SPIRIT:
    case CARD_KIND_TOON:
    case CARD_KIND_UNION:
    case 10:
    case 12:
    case 11:
        return 1;
    default:
        return 0;
    }
}
