#include "../../game/network_text.h"

/* The first six bytes identify a NAT negotiation packet. */
unsigned char gGsNatPacketMarker[8] = {
    0xfd, 0xfc, 0x1e, 0x66, 0x6a, 0xb2, 0x00, 0x00,
};
