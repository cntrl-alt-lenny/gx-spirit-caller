#include "ov004_wifi.h"

void Ov004_PressScrollArrow(int state) {
    gOv004_ScrollBar->state = state;
    gOv004_ScrollBar->event = state == SCROLL_ARROW_UP ? SCROLL_EVENT_UP : SCROLL_EVENT_DOWN;
}
