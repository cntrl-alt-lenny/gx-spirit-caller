#include "../game/card_tests.h"
#include "../game/card_data.h"

int Card_IsToken(int id) {
    return Card_GetKind(id) == 9;
}
