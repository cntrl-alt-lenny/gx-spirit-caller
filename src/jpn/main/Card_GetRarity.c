#include "../game/card_data.h"

u32 Card_GetRarity(int id) {
    return Card_GetData(id)->rarity;
}
