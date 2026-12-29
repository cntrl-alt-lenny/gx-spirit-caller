#include "../game/card_properties.h"
#include "../game/card_data.h"

u32 Card_GetType(int id) {
    return Card_GetData(id)->type;
}
