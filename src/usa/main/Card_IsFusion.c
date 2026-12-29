#include "../game/card_tests.h"
#include "../game/card_data.h"

int Card_IsFusion(int id) {
    return Card_GetFrame(id) == 3;
}
