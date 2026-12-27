#include "../game/card_data.h"

u32 Card_GetKind(int id) {
    return Card_GetData(id)->kind;
}
