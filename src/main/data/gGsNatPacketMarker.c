#include "game/network_text.h"

/* gGsNatPacketMarker (8 bytes, 4-aligned): NATNEG (GameSpy NAT-negotiation)
 * packet magic/fingerprint, bytes 0-5. 5 readers (matches census exactly):
 * DwcMatch_RouteUdpDatagram (packet-type dispatch, src/main/DwcMatch_RouteUdpDatagram.s:67-68,86;
 * relocs.txt from:0x020507b0), GsNat_AcknowledgeResult/GsNat_SendCommand7AndSetDeadline (outgoing
 * header stamp, .s:61/.s:83; relocs.txt from:0x02065538/0x02065ac8),
 * GsNat_SendInitialPackets (.s:164; relocs.txt from:0x02065d04), GsNat_HasPacketMarker
 * (already-landed C, src/main/GsNat_HasPacketMarker.legacy_sp3.c:9-13; relocs.txt
 * from:0x02065e3c) -- `return memcmp(arg, gGsNatPacketMarker, 6) == 0;`.
 * Bytes 6-7 are zero padding, unreferenced by any known consumer (all use
 * length 6).
 * Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
unsigned char gGsNatPacketMarker[8] = {
    0xfd, 0xfc, 0x1e, 0x66, 0x6a, 0xb2, 0x00, 0x00,
};
