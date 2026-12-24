#include "../game/ov006_core.h"

int Ov006_ChooseSortKeys(CardStore *store, int list) {
    int sort = gOv006_SortOrders[list];

    gOv006_Order.sortKeys = SORT_KEY(sort);
    if (sort != SORT_NAME) {
        if (sort != SORT_ICON && sort != SORT_FRAME) {
            gOv006_Order.sortKeys |= SORT_KEY_THEN_FRAME;
        }
        gOv006_Order.sortKeys |= SORT_KEY_THEN_NAME;
    }
    return 1;
}
