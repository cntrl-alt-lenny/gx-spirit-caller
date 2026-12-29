#include "../game/dwc_match.h"

extern DwcMatchWork *gDwcMatchWork;

void *DwcMatch_GetWork(void) {
    return gDwcMatchWork;
}
