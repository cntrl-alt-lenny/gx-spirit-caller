#include "../game/card_data.h"

void Card_Take(int id, int count) {
    int remaining = Card_GetOwnedCount(id) - count;

    if (remaining <= 0) {
        remaining = 0;
    }
    Card_SetOwnedCount(id, remaining);
}
