/* DwcMatch_SetWork: write u32 at gDwcMatchWork+0x0. */

#include "../game/dwc_peers.h"

extern char gDwcMatchWork[];

void DwcMatch_SetWork(void *p) {
    *(void **)gDwcMatchWork = p;
}
