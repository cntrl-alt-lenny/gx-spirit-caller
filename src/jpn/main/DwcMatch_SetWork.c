#include "../game/dwc_match.h"
#include "../game/dwc_peers.h"

extern DwcMatchWork *gDwcMatchWork;

void DwcMatch_SetWork(void *p) {
    gDwcMatchWork = p;
}
