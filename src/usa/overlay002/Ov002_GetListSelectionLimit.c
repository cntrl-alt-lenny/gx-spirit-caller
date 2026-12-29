#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

int Ov002_GetListSelectionLimit(void) {
    int limit = 1;
    int mode = CARD_LIST.mode;
    int available;

    if (mode <= 5) {
        return 0;
    }
    if (mode == LIST_FIXED_ALL || (unsigned)(mode - LIST_ADJUSTED_ALL) <= 1) {
        return CARD_LIST.count;
    }

    if (mode > LIST_CHOOSE_ONE) {
        if (mode < LIST_FIXED_ALL) {
            limit = mode - LIST_CHOOSE_ONE;
            goto tail;
        }
    }
    if (mode > LIST_ADJUSTED_BASE) {
        if (mode < LIST_ADJUSTED_ALL) {
            limit = mode - LIST_ADJUSTED_BASE;
        }
    }
tail:
    available = CARD_LIST.count;
    if ((unsigned)limit >= (unsigned)available) {
        limit = available;
    }
    return limit;
}
