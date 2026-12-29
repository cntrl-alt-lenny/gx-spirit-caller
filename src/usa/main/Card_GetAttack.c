#include "../game/card_properties.h"
#include "../game/card_data.h"

int Card_GetAttack(int id) {
    u32 tens = Card_GetData(id)->attack;

    if (tens == CARD_STAT_UNKNOWN) {
        return 0;
    }
    return (int)tens * 10;
}
