#include "ov004_wifi.h"

int Ov004_GetTouchedScrollPart(void) {
    UiRect rect;
    int i;

    Ov004_GetScrollBarRect(SCROLL_PART_THUMB, &rect);
    if (Ov004_IsRectRepeated(&rect)) {
        return SCROLL_PART_THUMB;
    }
    for (i = SCROLL_PART_ARROW_UP; i <= SCROLL_PART_ARROW_DOWN; i++) {
        Ov004_GetScrollBarRect(i, &rect);
        if (Ov004_IsRectRepeated(&rect)) {
            return i;
        }
    }
    Ov004_GetScrollBarRect(SCROLL_PART_TRACK, &rect);
    return Ov004_IsRectTouched(&rect) ? SCROLL_PART_TRACK : SCROLL_PART_NONE;
}
