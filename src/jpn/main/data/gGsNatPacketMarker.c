#include "../../game/network_text.h"

/* gGsNatPacketMarker (8 bytes, 4-aligned): NATNEG (GameSpy NAT-negotiation) packet magic/fingerprint,
 * bytes 0-5. 5 readers (matches census exactly): Bytes 6-7 are zero padding, unreferenced by any known
 * consumer (all use length 6). Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
unsigned char gGsNatPacketMarker[8] = {
    0xfd, 0xfc, 0x1e, 0x66, 0x6a, 0xb2, 0x00, 0x00,
};
