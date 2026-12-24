#include "../game/ov006_core.h"

int Ov006_InitPackPage(PackPage *page, int keepPlace) {
    Fill32(0, &gOv006_PackPage, sizeof(PackPage));
    page->step = 0;
    page->stepFrame = 0;
    page->keepsPlace = keepPlace;
    Ov006_CountPackCards(page);
    return 1;
}
