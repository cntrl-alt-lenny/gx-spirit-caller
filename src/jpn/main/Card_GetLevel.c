#include "../game/card_properties.h"
#include "../game/card_data.h"

u32 Card_GetLevel(int id) {
    return Card_GetData(id)->level;
}
