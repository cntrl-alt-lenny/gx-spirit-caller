#include "../game/ov006_core.h"

int Ov006_GetFilter(CardStore *store, int list, int filter) {
    return gOv006_Filters[list][filter];
}
