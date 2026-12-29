#include "../game/card_properties.h"
#include "../game/card_data.h"

int Card_GetAttackOrUnknown(int id) {
    u32 tens = Card_GetData(id)->attack;

    if (tens == CARD_STAT_UNKNOWN) {
        return 0xffff;
    }
    return (int)tens * 10;
}
