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

    if (mode > LIST_CHOOSE_ONE && mode < LIST_FIXED_ALL) {
        limit = mode - LIST_CHOOSE_ONE;
    } else if (mode > LIST_ADJUSTED_BASE && mode < LIST_ADJUSTED_ALL) {
        limit = mode - LIST_ADJUSTED_BASE;
    }
    available = CARD_LIST.count;
    if ((unsigned)limit >= (unsigned)available) {
        limit = available;
    }
    return limit;
}
