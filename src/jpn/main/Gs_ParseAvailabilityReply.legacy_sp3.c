#include "../game/gs_sockets.h"
#include "../game/system_values.h"

#include <runtime/string.h>

#include "../game/datagrams.h"


/* Only accept flags from the expected server and port. */
int Gs_ParseAvailabilityReply(signed char *reply, int len, unsigned char *sender, int *out) {
    int flags;
    SocketAddress *from = (SocketAddress *)sender;

    if (len < 7) {
        return 1;
    }
    if (memcmp(&from->address, &gGsAvailabilityCheck.server.address, 4) != 0) {
        return 1;
    }
    if (from->port != gGsAvailabilityCheck.server.port) {
        return 1;
    }
    if (memcmp((unsigned char *)reply, gGsAvailabilityReplyHeader, 3) != 0) {
        return 1;
    }
    flags = (reply[3] << 24) & 0xff000000;
    flags |= (reply[4] << 16) & 0xff0000;
    flags |= (reply[5] << 8) & 0xff00;
    flags |= reply[6] & 0xff;
    *out = flags;
    return 0;
}
