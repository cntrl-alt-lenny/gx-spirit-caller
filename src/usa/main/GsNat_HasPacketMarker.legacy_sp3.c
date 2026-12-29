#include "../game/nat_session.h"
#include <runtime/string.h>
#include "../game/network_text.h"

int GsNat_HasPacketMarker(const unsigned char *arg) {
    return memcmp(arg, gGsNatPacketMarker, 6) == 0;
}
