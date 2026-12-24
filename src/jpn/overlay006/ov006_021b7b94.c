#include "../game/ov006_core.h"

int Ov006_SetSortOrder(CardStore *store, int list, int sort) {
    gOv006_SortOrders[list] = sort;
    return 1;
}
