#include "game/ov002_list.h"
#include "game/ov002_card_tables.h"

int Ov002_FindCardListHandlerIndex(unsigned int key) {
    int lo = 0, hi = CARD_LIST_HANDLERS - 1;

    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (gOv002_CardListHandlers[mid].card < key) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (key != gOv002_CardListHandlers[lo].card) {
        return -1;
    }
    return lo;
}
