#include "ov004_wifi.h"

/* Moves the thumb with the stylus, until that is lifted or too far to the left. */
void Ov004_DragScrollBar(void) {
    UiPoint point;
    int position;

    if (Ov004_IsRectHeld(&gOv004_WholeScreen)) {
        Ov004_GetStylusPoint(&point);
        if (point.x >= gOv004_ScrollBar->corner.x - 30) {
            position =
                gOv004_ScrollBar->grabbedPosition + (point.y - gOv004_ScrollBar->grabbedAt.y);
            if (position < 0) {
                position = 0;
            } else {
                int max =
                    gOv004_ScrollBar->length - gOv004_ScrollThumbHeights.values[gOv004_ScrollBar->size];
                if (position >= max) {
                    position = max;
                }
            }
            Ov004_SetScrollSound(position);
            Ov004_PlaceScrollThumb(position);
            gOv004_ScrollBar->event = SCROLL_EVENT_DRAGGED;
            return;
        }
    }
    Ov004_StopSound();
    gOv004_ScrollBar->state = SCROLL_IDLE;
    gOv004_ScrollBar->event = SCROLL_EVENT_MOVED;
}
