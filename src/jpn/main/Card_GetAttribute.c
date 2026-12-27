#include "../game/card_data.h"

u32 Card_GetAttribute(int id) {
    return Card_GetData(id)->attribute;
}
