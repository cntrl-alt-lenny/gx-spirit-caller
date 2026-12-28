#ifndef GAME_OV002_LIST_VIEW_H_
#define GAME_OV002_LIST_VIEW_H_

#include "ov002_dialog.h"

enum {
    SORT_LIST_ORDER, SORT_NAME, SORT_ATTACK, SORT_DEFENCE, SORT_LEVEL,
    SORT_FRAME, SORT_ATTRIBUTE, SORT_TYPE, SORT_COUNT
};

enum { SLIDER_PAGE_BACK = -2, SLIDER_BACK, SLIDER_NONE, SLIDER_NEXT,
       SLIDER_PAGE_NEXT, SLIDER_THUMB };

/* Starts at 0x1f8 in the dialogue. The C++ draw method supplies the first word. */
typedef struct {
    void *vtable;
    int x, y, hit, pressed, dragPart, thumbOffset, grabOffset, repeatTicks;
    u8 shown;
    char pad25[3];
    int width, border, thumbSize, trackLength;
    u8 horizontal;
    char pad39[3];
    int top, min, max, pageSize;
} Ov002Slider;

/* Sorting temporarily uses the high half of each display entry. */
typedef union {
    u32 word;
    struct { u16 value, key; };
} Ov002SortEntry;

typedef struct Ov002ListView {
    int active, mode;
    char pad8[0x18];
    int index, count, scroll;
    char pad2C[0x38];
    int sort;
    Ov002SortEntry *entries, *scratch, *cardIds;
    char pad74[0x184];
    Ov002Slider slider;
} Ov002ListView;

#endif /* GAME_OV002_LIST_VIEW_H_ */
