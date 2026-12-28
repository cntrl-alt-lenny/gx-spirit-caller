/* Dwc_InitDefaultConnection: Dwc_InitConnection with DMA channel 3 and compute priority 20. */
#include "../game/dwc_session.h"

extern void Dwc_InitConnection(DwcLink *link, int dmaNumber, int unused, int computePriority);

void Dwc_InitDefaultConnection(DwcLink *link) {
    Dwc_InitConnection(link, 3, 1, 20);
}
