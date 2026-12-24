/* game/ov000_curve.h: the scroll bar of overlay 0, for the pen.
 *
 * It scrolls through `total` lines of which `page` are shown, and has an arrow at both ends. */
#ifndef GAME_OV000_CURVE_H_
#define GAME_OV000_CURVE_H_

#include "game/types.h"

/* The part of the bar at a point. */
enum {
    SCROLL_NOTHING = -1, SCROLL_ARROW_UP = 1, SCROLL_ABOVE_THUMB, SCROLL_THUMB, SCROLL_BELOW_THUMB,
    SCROLL_ARROW_DOWN
};

typedef struct Ov000Curve {
    unsigned active : 1;            /* takes input */
    unsigned shown : 1;             /* set, but nothing here reads it */
    unsigned dragging : 4;          /* 1: the pen holds the thumb */
    unsigned x : 9, y : 9, width : 8;
    unsigned height : 8, arrowHeight : 8, thumbHeight : 8, : 8;
    unsigned value : 16;            /* 0x08: the first line that is shown */
    unsigned total : 16;
    unsigned page : 8;
    signed grip : 9;                /* from the pen to the top of the thumb */
    unsigned thumbY : 9;
    signed action : 4;              /* the part being touched, or SCROLL_NOTHING */
    unsigned : 2;
    signed touched : 4;             /* 0x10: the part where the pen came down */
    unsigned repeat : 5, : 23;      /* frames, for repeating a part that stays touched */
} Ov000Curve;                       /* 0x14 bytes */

extern void Ov000_InitScrollBar(Ov000Curve *bar, int x, int y, int width, int height,
    int arrowHeight, int thumbHeight, int total, int page);
extern void Ov000_SetScrollBarActive(Ov000Curve *bar, u32 active);
extern u32 Ov000_GetThumbY(Ov000Curve *bar);
extern u32 Ov000_GetScrollValue(Ov000Curve *bar);
extern void Ov000_SetScrollValue(Ov000Curve *bar, int value);
extern void Ov000_UpdateScrollBar(Ov000Curve *bar);         /* touch input */

#endif /* GAME_OV000_CURVE_H_ */
