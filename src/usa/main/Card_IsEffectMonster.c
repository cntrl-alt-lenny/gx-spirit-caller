#include "../game/card_tests.h"
#include "../game/card_data.h"

int Card_IsEffectMonster(int id) {
    switch (Card_GetKind(id)) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 6:
    case 8:
    case 10:
    case 12:
    case 11:
        return 1;
    default:
        return 0;
    }
}
