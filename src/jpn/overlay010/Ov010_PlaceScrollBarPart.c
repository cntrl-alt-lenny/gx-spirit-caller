#include "../game/ov010_core.h"

#define PART_WIDTH 24
#define ARROW_HEIGHT 20
#define THUMB_HEIGHT 21

static inline void setArea(Area *area, int left, int top, int right, int bottom) {
    area->left = left;
    area->top = top;
    area->right = right;
    area->bottom = bottom;
}

/* Places an arrow, or, when both are there, the track between them and the two ends of the way of
 * the thumb. The track does not use x and y. */
void Ov010_PlaceScrollBarPart(RangeScrollBar *bar, int part, int x, int y) {
    switch (part) {
    case BAR_PART_BACK:
        setArea(&bar->base.back, x, y, x + PART_WIDTH, y + ARROW_HEIGHT);
        break;
    case BAR_PART_ON:
        setArea(&bar->base.on, x, y, x + PART_WIDTH, y + ARROW_HEIGHT);
        break;
    case BAR_PART_TRACK: {
        int top, right, bottom, left;

        top = bar->base.back.bottom;
        right = bar->base.on.right;
        bottom = bar->base.on.top + 4;
        left = bar->base.back.left;
        setArea(&bar->base.track, left, top, right, bottom);
        left = bar->base.back.left;
        top = bar->base.back.bottom;
        setArea(&bar->base.thumb, left, top, left + PART_WIDTH, top + THUMB_HEIGHT);
        left = bar->base.on.left;
        top = bar->base.on.top;
        setArea(&bar->base.thumbEnd, left, top + 4 - THUMB_HEIGHT, left + PART_WIDTH, top + 4);
        bar->base.value = 0;
        bar->base.max = bar->base.thumbEnd.top - bar->base.thumb.top;
        bar->base.offset = bar->base.thumb.top;
        break;
    }
    }
}
