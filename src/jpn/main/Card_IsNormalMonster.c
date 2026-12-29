#include "../game/card_tests.h"
#include "../game/card_data.h"

int Card_IsNormalMonster(int id) {
    return Card_GetKind(id) == 0;
}
