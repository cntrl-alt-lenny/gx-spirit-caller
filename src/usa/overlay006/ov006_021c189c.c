#include "../game/ov006_core.h"

int Ov006_InitRecipePage(RecipePage *page, int startOnList) {
    Fill32(0, &gOv006_RecipePage, sizeof(RecipePage));
    page->step = 0;
    page->stepFrame = 0;
    page->startsOnList = startOnList;
    return 1;
}
