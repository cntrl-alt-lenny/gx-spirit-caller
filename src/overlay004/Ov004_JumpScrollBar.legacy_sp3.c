#include "ov004_wifi.h"

/* Puts the middle of the thumb where the track was touched. */
void Ov004_JumpScrollBar(void) {
    UiPoint point;
    int position;
    int size;

    Ov004_GetStylusPoint(&point);
    size = gOv004_ScrollThumbHeights.values[gOv004_ScrollBar->size];
    position = point.y - gOv004_ScrollBar->corner.y - ((u32)size >> 1);
    if (position < 0) {
        position = 0;
    } else if (position >= gOv004_ScrollBar->length - size) {
        position = gOv004_ScrollBar->length - size;
    }
    Ov004_PlaceScrollThumb(position);
    gOv004_ScrollBar->event = SCROLL_EVENT_MOVED;
}
