#include "../game/dwc_search.h"
#include "../game/dwc_match.h"

/* A GsReportAddressCallback: keeps this console's public address and port. */
void DwcMatch_SetPublicAddress(unsigned int address, unsigned short port, void *user) {
    DWC_MATCH->publicAddress = address;
    DWC_MATCH->publicPort = port;
}
