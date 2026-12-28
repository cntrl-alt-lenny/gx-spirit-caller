#include "../game/ov006_core.h"

int Ov006_LoadCardLimits(CardStore *store) {
    int i;

    Fill32(0, gOv006_CardLimits, sizeof(gOv006_CardLimits));
    for (i = 1; i < gCardTableLength; i++) {
        gOv006_CardLimits[i] = Card_GetDeckLimit(Card_GetId(i));
    }
    return 1;
}
