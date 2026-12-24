#include "../game/ov000_story.h"

/* One frame of touch input. A part that stays touched scrolls at once, after 16 frames, and from
 * then on every fourth frame. */
void Ov000_UpdateScrollBar(Ov000Curve *bar) {
    int x, y;
    int part;
    u32 thumbY;

    if (!bar->active) {
        return;
    }
    bar->action = SCROLL_NOTHING;
    bar->thumbY = Ov000_PlaceThumb(bar);
    if (!Touch_IsHeld() && !Touch_IsReleased()) {
        return;
    }
    Touch_GetPoint(&x, &y);
    part = Ov000_FindScrollBarPart(bar, x, y);

    switch (bar->dragging) {
    case 0:
        thumbY = Ov000_PlaceThumb(bar);
        if (Touch_IsPressed()) {
            bar->action = part;
            bar->touched = bar->action;
            bar->repeat = 0;
            if (bar->action == SCROLL_THUMB) {
                bar->dragging = 1;
                bar->grip = thumbY - y;
            }
        }
        if (part == bar->touched) {
            if (Touch_IsHeld()) {
                bar->action = part;
            }
            if (!(bar->repeat & 0xf)) {
                switch (bar->action) {
                case 0:
                    break;
                case SCROLL_ARROW_UP:
                    Ov000_ScrollUp(bar);
                    break;
                case SCROLL_ABOVE_THUMB:
                    Ov000_ScrollPageUp(bar);
                    break;
                case SCROLL_THUMB:
                    break;
                case SCROLL_BELOW_THUMB:
                    Ov000_ScrollPageDown(bar);
                    break;
                case SCROLL_ARROW_DOWN:
                    Ov000_ScrollDown(bar);
                    break;
                }
            }
            if (bar->repeat < 16) {
                bar->repeat++;
            } else {
                bar->repeat = 13;
            }
        }
        bar->thumbY = Ov000_PlaceThumb(bar);
        break;
    case 1:
        if (Touch_IsReleased()) {
            bar->dragging = 0;
        } else {
            if ((u32)y < bar->y + bar->arrowHeight - bar->grip) {
                bar->thumbY = bar->y + bar->arrowHeight;
            } else if ((u32)y > bar->y + bar->height - bar->arrowHeight - bar->thumbHeight
                    - bar->grip) {
                bar->thumbY = bar->y + bar->height - bar->arrowHeight - bar->thumbHeight;
            } else {
                bar->thumbY = y + bar->grip;
            }
        }
        bar->value = (u16)Ov000_FindScrollValue(bar);
        bar->action = SCROLL_THUMB;
        break;
    }
}
