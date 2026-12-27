#include "../game/card_data.h"

int Card_IsSpirit(int id) {
    return Card_GetKind(id) == 7;
}
