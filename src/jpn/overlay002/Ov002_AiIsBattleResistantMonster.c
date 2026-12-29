#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_prediction.h"

int Ov002_AiIsBattleResistantMonster(int cardId) {
    switch (cardId) {
    case SATELLITE_CANNON:
    case 0x1437:
    case 0x1441:
    case OBNOXIOUS_CELTIC_GUARD:
    case VISER_DES:
    case SPIRIT_REAPER:
    case 0x1598:
    case EXODIA_NECROSS:
    case MARSHMALLON:
    case 0x1855:
    case 0x19ff:
    case 0x1a00:
    case 0x1aad:
        return 1;
    }
    return 0;
}
