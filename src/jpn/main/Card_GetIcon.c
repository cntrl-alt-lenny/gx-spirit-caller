#include "../game/card_properties.h"
#include "../game/card_data.h"

u32 Card_GetIcon(int id) {
    return Card_GetData(id)->icon;
}
