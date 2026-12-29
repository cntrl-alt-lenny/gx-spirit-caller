#include "../game/dwc_match.h"

extern void *gDwcMatchWork;

void *DwcMatch_GetWork(void) {
    return gDwcMatchWork;
}
