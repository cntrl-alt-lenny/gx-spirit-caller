#include <nitro/mi.h>
#include <runtime/string.h>

#include "../game/dwc_match.h"
#include "../game/datagrams.h"

extern void GsNat_DispatchPacket(unsigned char *data, int length, int from);
extern unsigned char gGsNatPacketMarker[]; /* the 6 bytes that start a NAT negotiation packet */

/* A datagram on the game's socket: server list queries (0xfe 0xfd or '\') go to this console's
 * entry, NAT negotiation packets to the negotiation. Returns 1 if it was one of these. */
int DwcMatch_RouteUdpDatagram(Gt2Socket *socket, int address, int port, void *data, int length) {
    SocketAddress from;
    unsigned char first;
    unsigned char *bytes = data;

    if (length == 0 || bytes == 0) return 0;
    Fill32(0, &from, sizeof(from));
    from.family = ADDRESS_FAMILY_IPV4;
    from.port = SWAP_BYTES_16(port);
    from.address = address;
    first = bytes[0];
    if ((first == 0xfe && bytes[1] == 0xfd) || first == '\\') {
        if (DWC_MATCH->report) {
            GsReport_HandleQueryPacket(DWC_MATCH->report, (signed char *)bytes, length, &from);
        }
    } else if (memcmp(bytes, gGsNatPacketMarker, 6) == 0) {
        GsNat_DispatchPacket(bytes, length, (int)&from);
    } else {
        int result;

        if (first != 0xfe) {
            result = 0;
        } else {
            return 0;
        }
        return result;
    }
    return 1;
}
