/* game/ov005_core.h: shared declarations for overlay 5, the screen parts that other overlays use:
 * a name keyboard, a list with a scroll bar, dialogs. */
#ifndef GAME_OV005_CORE_H_
#define GAME_OV005_CORE_H_

#include "game/types.h"

typedef struct {
    short left, top, right, bottom;
} ScrollBarArea;

/* What the player touches; the scroll bar moves as long as the touch lasts. */
enum {
    SCROLL_NONE,
    SCROLL_THUMB,
    SCROLL_BACK_ONE,                /* the arrow at the start */
    SCROLL_ON_ONE,                  /* the arrow at the end */
    SCROLL_BACK_PAGE,               /* the track before the thumb */
    SCROLL_ON_PAGE                  /* the track behind it */
};

enum {
    SCROLL_AREA_TRACK, SCROLL_AREA_BACK, SCROLL_AREA_ON,
    SCROLL_AREA_THUMB,              /* the thumb at value 0 */
    SCROLL_AREA_THUMB_END,          /* the thumb at the highest value */
    SCROLL_AREAS
};

typedef struct {
    int horizontal;
    int value;                      /* the first row on the screen */
    int max;
    int page;
    int offset;                     /* goes down when the value goes up */
    int active;
    int action;
    int timer;                      /* repeats an arrow or a page */
    int x, y;                       /* 0x20: where the thumb was touched */
    int savedOffset, savedValue;    /* offset and value at that time */
    int lastValue;
    union {
        ScrollBarArea areas[SCROLL_AREAS];
        struct {                    /* the same five */
            ScrollBarArea track, back, on, thumb, thumbEnd;
        };
    };
} ScrollBar;                        /* 0x5c bytes */
extern ScrollBar gOv005_ScrollBar;

/* Always clears gOv005_ScrollBar. Some callers give it a scroll bar; overlays 10 and 15 even give
 * one of their own, which does not change. */
extern int Ov005_ClearScrollBar();
extern int Ov005_UpdateScrollBar(ScrollBar *scrollBar);
extern int Ov005_GetScrollThumbPosition(ScrollBar *scrollBar);   /* in pixels, along the bar */

#endif /* GAME_OV005_CORE_H_ */
