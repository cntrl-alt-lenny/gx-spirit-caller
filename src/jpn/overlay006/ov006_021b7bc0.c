#include "../game/ov006_core.h"

int Ov006_SetFilter(CardStore *store, int list, int filter, int value) {
    gOv006_Filters[list][filter] = value;
    return 1;
}
