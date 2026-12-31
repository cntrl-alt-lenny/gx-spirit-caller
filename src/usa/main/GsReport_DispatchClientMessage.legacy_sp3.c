#include "runtime/intrinsics.h"
#include "../game/datagrams.h"

#include "../game/network_tables.h"

/* A message of another console, via the server: the start of a NAT negotiation (6 fixed bytes, then
 * its cookie) or a message for the game. */
void GsReport_DispatchClientMessage(GsReport *report, unsigned char *data, int size) {
    NegotiationMagic magic = gGsReportNatRequestMagic;
    int i;
    int match = 1;
    unsigned char *p = magic.b;
    unsigned int cookie;

    if (size >= 10) {
        for (i = 0; i < 6; i++, p++) {
            if (*p != data[i]) {
                match = 0;
                break;
            }
        }
    } else {
        match = 0;
    }
    if (match) {
        __memcpy(&cookie, data + 6, 4);
        if (report->natRequested == 0) {
            return;
        }
        report->natRequested(SWAP_BYTES_32(cookie), report->user);
    } else {
        if (report->received == 0) {
            return;
        }
        report->received(data, size, report->user);
    }
}
