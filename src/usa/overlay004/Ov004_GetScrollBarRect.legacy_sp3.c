#include "ov004_wifi.h"

#define SCROLL_BAR_WIDTH 12
#define SCROLL_ARROW_HEIGHT 13

void Ov004_GetScrollBarRect(int part, UiRect *rect) {
    rect->left = gOv004_ScrollBar->corner.x;
    rect->right = rect->left + SCROLL_BAR_WIDTH;
    switch (part) {
    case SCROLL_PART_NONE:
        break;
    case SCROLL_PART_THUMB:
        rect->top = gOv004_ScrollBar->corner.y + gOv004_ScrollBar->position;
        rect->bottom = rect->top + gOv004_ScrollThumbHeights.values[gOv004_ScrollBar->size];
        break;
    case SCROLL_PART_ARROW_UP:
        rect->top = gOv004_ScrollBar->corner.y - SCROLL_ARROW_HEIGHT;
        rect->bottom = gOv004_ScrollBar->corner.y;
        break;
    case SCROLL_PART_ARROW_DOWN:
        rect->top = gOv004_ScrollBar->corner.y + gOv004_ScrollBar->length;
        rect->bottom = rect->top + SCROLL_ARROW_HEIGHT;
        break;
    case SCROLL_PART_TRACK:
        rect->top = gOv004_ScrollBar->corner.y;
        rect->bottom = rect->top + gOv004_ScrollBar->length;
        break;
    }
}
