#include "../game/ov005_core.h"

extern void Touch_GetPoint(int *x, int *y);      /* the touched point */
extern u32 Touch_IsPressed(void);                 /* touched since the last frame */
extern u32 Touch_IsReleased(void);                 /* let go since the last frame */
extern u32 Touch_IsHeld(void);                 /* touched now */

/* An arrow or a page acts at once, again after 20 frames, and then after every third one. */
#define REPEATS(bar) ((bar)->timer == 0 || (bar)->timer == 20)
static inline void countFrame(ScrollBar *bar) {
    bar->timer++;
    if (bar->timer > 20) {
        bar->timer -= 3;
    }
}

/* Where the thumb is. The function below has this formula many times more, because the code only
 * matches with variables that differ from place to place. */
static inline int getPosition(ScrollBar *bar, int horizontal) {
    if (horizontal == 0) {
        short start = bar->thumb.top, end = bar->thumbEnd.top;

        return start + (end - start) * bar->value / bar->max;
    } else {
        short start = bar->thumb.left, end = bar->thumbEnd.left;

        return start + (end - start) * bar->value / bar->max;
    }
}

/* Once a frame: finds out what the player touches, and moves the value as long as the touch lasts.
 * The thumb follows the stylus; the arrows change the value by 1, the track by a page. */
int Ov005_UpdateScrollBar(ScrollBar *bar) {
    int x, y;
    int touchX, touchY;

    if (!Touch_IsHeld() && !Touch_IsReleased()) {
        return 1;
    }
    Touch_GetPoint(&x, &y);
    if (bar->active == 0) {
        if (Touch_IsPressed()) {
            int belowTop, behindLeft, onThumb, horizontal, top, left;

            horizontal = bar->horizontal;
            onThumb = 0;
            if (horizontal == 0) {
                int left = bar->thumb.left;
                int across;

                belowTop = 0;
                across = 0;
                if (x >= left && x <= bar->thumb.right) {
                    across = 1;
                }
                if (across) {
                    int position;

                    if (horizontal == 0) {
                        top = bar->thumb.top;
                        position = top + (bar->thumbEnd.top - top) * bar->value / bar->max;
                    } else {
                        position = left + (bar->thumbEnd.left - left) * bar->value / bar->max;
                    }
                    if (y >= position) {
                        belowTop = 1;
                    }
                }
                if (belowTop) {
                    int position;

                    if (horizontal == 0) {
                        int top = bar->thumb.top;

                        position = top + (bar->thumbEnd.top - top) * bar->value / bar->max;
                    } else {
                        position = left + (bar->thumbEnd.left - left) * bar->value / bar->max;
                    }
                    if (y <= bar->thumb.bottom + position - bar->thumb.top) {
                        onThumb = 1;
                    }
                }
            } else {
                int top = bar->thumb.top;
                int across;

                behindLeft = 0;
                across = 0;
                if (y >= top && y <= bar->thumb.bottom) {
                    across = 1;
                }
                if (across) {
                    int position;

                    if (horizontal == 0) {
                        position = top + (bar->thumbEnd.top - top) * bar->value / bar->max;
                    } else {
                        left = bar->thumb.left;
                        position = left + (bar->thumbEnd.left - left) * bar->value / bar->max;
                    }
                    if (x >= position) {
                        behindLeft = 1;
                    }
                }
                if (behindLeft) {
                    int position;

                    if (horizontal == 0) {
                        position = top + (bar->thumbEnd.top - top) * bar->value / bar->max;
                    } else {
                        int left = bar->thumb.left;

                        position = left + (bar->thumbEnd.left - left) * bar->value / bar->max;
                    }
                    if (x <= bar->thumb.right + position - bar->thumb.left) {
                        onThumb = 1;
                    }
                }
            }
            if (onThumb) {
                bar->action = SCROLL_THUMB;
                bar->x = x;
                bar->y = y;
                bar->savedOffset = bar->offset;
                bar->savedValue = bar->value;
                bar->lastValue = bar->value;
            } else if ((touchX = x) >= bar->back.left && touchX <= bar->back.right
                && (touchY = y) >= bar->back.top && touchY <= bar->back.bottom) {
                bar->action = SCROLL_BACK_ONE;
            } else if (x >= bar->on.left && x <= bar->on.right
                && y >= bar->on.top && y <= bar->on.bottom) {
                bar->action = SCROLL_ON_ONE;
            } else if (touchX >= bar->track.left && touchX <= bar->track.right
                && (touchY = y) >= bar->track.top && touchY <= bar->track.bottom) {
                bar->action = (horizontal == 0 ? touchY : touchX) < getPosition(bar, horizontal)
                    ? SCROLL_BACK_PAGE : SCROLL_ON_PAGE;
            } else {
                bar->action = SCROLL_NONE;
            }
            if (bar->action != SCROLL_NONE) {
                bar->active = 1;
                bar->timer = 0;
            }
        }
    } else {
        if (!Touch_IsHeld()) {
            bar->action = SCROLL_NONE;
            bar->active = 0;
        }
    }
    if (bar->active != 0) {
        switch (bar->action) {
        case SCROLL_THUMB: {
            int max, delta, length, position, horizontal, start;

            /* How far the stylus has gone, but not further than the thumb can go. */
            horizontal = bar->horizontal;
            delta = horizontal == 0 ? y - bar->y : x - bar->x;
            length = horizontal == 0 ? bar->thumbEnd.top - bar->thumb.top
                                     : bar->thumbEnd.left - bar->thumb.left;
            max = horizontal == 0
                ? (start = bar->thumb.top, max = bar->max,
                    position = start + (bar->thumbEnd.top - start) * bar->savedValue / max, max)
                : (start = bar->thumb.left, max = bar->max,
                    position = start + (bar->thumbEnd.left - start) * bar->savedValue / max, max);
            if (position + delta < (horizontal == 0 ? bar->thumb.top : bar->thumb.left)) {
                delta = (horizontal == 0 ? bar->thumb.top : bar->thumb.left) - position;
            }
            {
                int limit;

                if (horizontal == 0) {
                    short start = bar->thumb.top, end = bar->thumbEnd.top;

                    limit = start + (end - start) * max / max;
                } else {
                    short start = bar->thumb.left, end = bar->thumbEnd.left;

                    limit = start + (end - start) * max / max;
                }
                if (position + delta > limit) {
                    if (horizontal == 0) {
                        short start = bar->thumb.top, end = bar->thumbEnd.top;

                        limit = start + (end - start) * max / max;
                    } else {
                        short start = bar->thumb.left, end = bar->thumbEnd.left;

                        limit = start + (end - start) * max / max;
                    }
                    delta = limit - position;
                }
            }
            /* The value for that place, rounded. */
            {
                int step, value, origin, moved;

                if (horizontal == 0) {
                    short start = bar->thumb.top, end = bar->thumbEnd.top;

                    step = start + (end - start) / max;
                } else {
                    short start = bar->thumb.left, end = bar->thumbEnd.left;

                    step = start + (end - start) / max;
                }
                moved = position + delta;
                if (horizontal == 0) {
                    origin = bar->thumb.top;
                } else {
                    origin = bar->thumb.left;
                }
                step -= origin;
                if (horizontal == 0) {
                    origin = bar->thumb.top;
                } else {
                    origin = bar->thumb.left;
                }
                value = (moved + step / 2 - origin) * max / length;
                if (value != bar->lastValue) {
                    bar->lastValue = value;
                    bar->value = value;
                    bar->offset = bar->savedOffset - (value - bar->savedValue);
                }
            }
            break;
        }
        case SCROLL_BACK_ONE:
            if ((touchX = x) >= bar->back.left && touchX <= bar->back.right
                && (touchY = y) >= bar->back.top && touchY <= bar->back.bottom) {
                if (REPEATS(bar) && bar->value > 0) {
                    bar->value--;
                    bar->offset++;
                }
                countFrame(bar);
            }
            break;
        case SCROLL_ON_ONE:
            if (x >= bar->on.left && x <= bar->on.right
                && y >= bar->on.top && y <= bar->on.bottom) {
                if (REPEATS(bar) && bar->value < bar->max) {
                    bar->value++;
                    bar->offset--;
                }
                countFrame(bar);
            }
            break;
        case SCROLL_BACK_PAGE:
            if ((touchX = x) >= bar->track.left && touchX <= bar->track.right
                && (touchY = y) >= bar->track.top && touchY <= bar->track.bottom) {
                int old;
                int before;             /* the touch is before the thumb */

                if (bar->horizontal == 0) {
                    int position;

                    if (bar->horizontal == 0) {
                        int start = bar->thumb.top, end = bar->thumbEnd.top;

                        old = bar->value;
                        position = start + (end - start) * old / bar->max;
                    } else {
                        int start = bar->thumb.left, end = bar->thumbEnd.left;

                        old = bar->value;
                        position = start + (end - start) * old / bar->max;
                    }
                    before = touchY < position;
                } else {
                    int position;

                    if (bar->horizontal == 0) {
                        int start = bar->thumb.top, end = bar->thumbEnd.top;

                        old = bar->value;
                        position = start + (end - start) * old / bar->max;
                    } else {
                        int start = bar->thumb.left, end = bar->thumbEnd.left;

                        old = bar->value;
                        position = start + (end - start) * old / bar->max;
                    }
                    before = touchX < position;
                }
                if (before) {
                    if (REPEATS(bar) && old > 0) {
                        bar->value -= bar->page;
                        if (bar->value < 0) {
                            bar->value = 0;
                        }
                        bar->offset -= bar->value - old;
                    }
                    countFrame(bar);
                }
            }
            break;
        case SCROLL_ON_PAGE:
            if ((touchX = x) >= bar->track.left && touchX <= bar->track.right
                && (touchY = y) >= bar->track.top && touchY <= bar->track.bottom) {
                int max;
                int old;
                int behind;             /* the touch is behind the thumb */

                if (bar->horizontal == 0) {
                    int position;

                    if (bar->horizontal == 0) {
                        int start = bar->thumb.top, end = bar->thumbEnd.top;

                        old = bar->value;
                        max = bar->max;
                        position = start + (end - start) * old / max;
                    } else {
                        int start = bar->thumb.left, end = bar->thumbEnd.left;

                        old = bar->value;
                        max = bar->max;
                        position = start + (end - start) * old / max;
                    }
                    behind = touchY > bar->thumb.bottom + position - bar->thumb.top;
                } else {
                    int position;

                    if (bar->horizontal == 0) {
                        int start = bar->thumb.top, end = bar->thumbEnd.top;

                        old = bar->value;
                        max = bar->max;
                        position = start + (end - start) * old / max;
                    } else {
                        int start = bar->thumb.left, end = bar->thumbEnd.left;

                        old = bar->value;
                        max = bar->max;
                        position = start + (end - start) * old / max;
                    }
                    behind = touchX > bar->thumb.right + position - bar->thumb.left;
                }
                if (behind) {
                    if (REPEATS(bar) && old < max) {
                        bar->value += bar->page;
                        if (bar->value >= bar->max) {
                            bar->value = bar->max;
                        }
                        bar->offset -= bar->value - old;
                    }
                    countFrame(bar);
                }
            }
            break;
        }
    }
    return 1;
}
