#include "game/card_data.h"
#include "game/card_kinds.h"

int Card_GetFrame(int id) {
    switch (Card_GetKind(id)) {
    case CARD_KIND_NORMAL:        return FRAME_NORMAL;
    case CARD_KIND_EFFECT:        return FRAME_EFFECT;
    case CARD_KIND_FUSION:        return FRAME_FUSION;
    case CARD_KIND_FUSION_EFFECT: return FRAME_FUSION;
    case CARD_KIND_RITUAL:        return FRAME_RITUAL;
    case CARD_KIND_RITUAL_EFFECT: return FRAME_RITUAL;
    case CARD_KIND_TOON:          return FRAME_EFFECT;
    case CARD_KIND_SPIRIT:        return FRAME_EFFECT;
    case CARD_KIND_UNION:         return FRAME_EFFECT;
    case CARD_KIND_TOKEN:         return FRAME_NORMAL;
    case 10:                      return 4;
    case 11:                      return 5;
    case 12:                      return 6;
    case CARD_KIND_SPELL:         return FRAME_SPELL;
    case CARD_KIND_TRAP:          return FRAME_TRAP;
    case 15:                      return 9;
    default:                      return FRAME_NORMAL;
    }
}
