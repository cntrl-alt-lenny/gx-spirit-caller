#include "../game/ov019_core.h"

typedef struct {
    ScrollBarArea areas[SCROLL_AREAS];
} ScrollBarAreas;

/* Gives the scroll bar of overlay 5 its place and its value, if the list needs one. */
int Ov019_SetScrollBar(DuelistList *list) {
    ScrollBar *scrollBar = &gOv005_ScrollBar;
    ScrollBarAreas layout = *(const ScrollBarAreas *)gOv019_ScrollBarAreas;
    int i;

    if (list->count > ROWS) {
        Ov005_ClearScrollBar(scrollBar);
        scrollBar->horizontal = 0;
        for (i = 0; i < SCROLL_AREAS; i++) {
            scrollBar->areas[i].left = layout.areas[i].left;
            scrollBar->areas[i].top = layout.areas[i].top;
            scrollBar->areas[i].right = layout.areas[i].right;
            scrollBar->areas[i].bottom = layout.areas[i].bottom;
        }
        scrollBar->value = list->top;
        scrollBar->max = list->count - ROWS;
        scrollBar->page = ROWS;
        scrollBar->offset = 0;
    }
    return 1;
}
