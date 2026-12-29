#include "../game/ov006_tables.h"

int Ov006_SetUpPackScrollBar(PackPage *page) {
    ListPlace *place = &page->places[page->place];

    if (place->scrolls) {
        ScrollBar *scrollBar = &gOv005_ScrollBar;
        ScrollBarAreas areas = gOv006_PackScrollBarAreas;
        int i;

        Ov005_ClearGlobalScrollBar(scrollBar);
        gOv005_ScrollBar.horizontal = 0;
        for (i = 0; i < SCROLL_AREAS; i++) {
            scrollBar->areas[i].left = areas.areas[i].left;
            scrollBar->areas[i].top = areas.areas[i].top;
            scrollBar->areas[i].right = areas.areas[i].right;
            scrollBar->areas[i].bottom = areas.areas[i].bottom;
        }
        scrollBar->value = place->first;
        scrollBar->max = place->count - PACK_ROWS;
        scrollBar->page = PACK_ROWS;
        scrollBar->offset = place->row;
    }
    return 1;
}
