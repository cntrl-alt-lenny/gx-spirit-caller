#include "../game/card_properties.h"
#include "../game/card_data.h"

void Card_Give(int id, int count) {
    int owned = Card_GetOwnedCount(id);
    int sum = count + owned;

    if (sum > 9) {
        sum = 9;
    }
    Card_SetOwnedCount(id, sum);

    if (Card_WasObtained(id) == 0) {
        Card_SetNew(id, 1);
    }
    Card_SetObtained(id, 1);
}
