#include "../game/card_rules.h"
#include "../game/card_tests.h"

int Card_IsLvMonster(int id) {
    return Card_GetLvFamily(id) > 0;
}
