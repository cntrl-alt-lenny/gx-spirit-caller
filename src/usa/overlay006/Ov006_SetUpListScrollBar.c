#include "../game/ov006_tables.h"

int Ov006_SetUpListScrollBar(ListPage *page) {
    ListView *view = &page->views[page->list];

    if (view->scrolls) {
        ScrollBar *scrollBar = &gOv005_ScrollBar;
        ScrollBarAreas listAreas = gOv006_ListScrollBarAreas;
        ScrollBarAreas relatedAreas = gOv006_RelatedScrollBarAreas;
        int i;

        Ov005_ClearGlobalScrollBar(&gOv005_ScrollBar);
        gOv005_ScrollBar.horizontal = 0;
        if (page->list == LIST_RELATED) {
            for (i = 0; i < SCROLL_AREAS; i++) {
                scrollBar->areas[i].left = relatedAreas.areas[i].left;
                scrollBar->areas[i].top = relatedAreas.areas[i].top;
                scrollBar->areas[i].right = relatedAreas.areas[i].right;
                scrollBar->areas[i].bottom = relatedAreas.areas[i].bottom;
            }
            scrollBar->value = view->first;
            scrollBar->max = view->rows - RELATED_ROWS;
            scrollBar->page = RELATED_ROWS;
            scrollBar->offset = view->row;
        } else {
            for (i = 0; i < SCROLL_AREAS; i++) {
                scrollBar->areas[i].left = listAreas.areas[i].left;
                scrollBar->areas[i].top = listAreas.areas[i].top;
                scrollBar->areas[i].right = listAreas.areas[i].right;
                scrollBar->areas[i].bottom = listAreas.areas[i].bottom;
            }
            scrollBar->value = view->first;
            scrollBar->max = view->rows - LIST_ROWS;
            scrollBar->page = LIST_ROWS;
            scrollBar->offset = view->row;
        }
    }
    return 1;
}
