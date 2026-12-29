#include "../game/card_tests.h"
#include "../game/card_data.h"

int Card_IsRitualMonster(int id) {
    return Card_GetFrame(id) == 2;
}
