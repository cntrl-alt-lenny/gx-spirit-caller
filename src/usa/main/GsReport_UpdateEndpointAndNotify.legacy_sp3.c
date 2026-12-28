#include "../game/datagrams.h"

extern char gGsReportEndpointFormat[];
extern int sscanf(const char *src, const char *format, ...);

/* Reads this console's public address and port from a text, and tells the game if they are new. */
void GsReport_UpdateEndpointAndNotify(GsReport *report, char *text) {
    unsigned int address;
    unsigned int portValue;
    unsigned short port;

    sscanf(text, gGsReportEndpointFormat, &address, &portValue);
    port = portValue;
    address = SWAP_BYTES_32(address);
    if (address == 0 || port == 0) {
        return;
    }
    if (report->publicAddress == address && report->publicPort == port) {
        return;
    }
    report->publicAddress = address;
    report->publicPort = port;
    report->addressFound(address, port, report->user);
}
