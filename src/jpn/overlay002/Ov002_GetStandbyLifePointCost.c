#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"

int Ov002_GetStandbyLifePointCost(int cardId) {
    switch (cardId) {
    case MIRROR_WALL:
        return 2000;
    case MESSENGER_OF_PEACE:
        return 100;
    case IMPERIAL_ORDER:
        return 700;
    case MASK_OF_BRUTALITY:
        return 1000;
    case FAIRY_BOX:
        return 500;
    case SPIRIT_S_INVITATION:
        return 500;
    case METAL_FIEND_TOKEN:
        return 1000;
    case 0x168c:
        return 500;
    case 0x168d:
        return 900;
    case 0x168e:
        return 500;
    case 0x168f:
        return 500;
    case 0x1690:
        return 500;
    case 0x1691:
        return 800;
    case SKULL_ARCHFIEND_OF_LIGHTNING:
        return 500;
    case DEGENERATE_CIRCUIT:
        return 500;
    default:
        return 0;
    }
}
