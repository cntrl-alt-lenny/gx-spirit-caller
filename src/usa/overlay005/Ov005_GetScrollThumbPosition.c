#include "../game/ov005_core.h"

/* Where the thumb is now, from its places at value 0 and at the highest value: the left edge of a
 * horizontal scroll bar, the top edge of the others. */
int Ov005_GetScrollThumbPosition(ScrollBar *scrollBar) {
    if (scrollBar->horizontal == 0) {
        short start = scrollBar->thumb.top;
        short end = scrollBar->thumbEnd.top;

        return start + (end - start) * scrollBar->value / scrollBar->max;
    } else {
        short start = scrollBar->thumb.left;
        short end = scrollBar->thumbEnd.left;

        return start + (end - start) * scrollBar->value / scrollBar->max;
    }
}
