#include "game/network_text.h"

/* gDwcApUsbNetworkName (12 bytes, 4-aligned): string constant.
 * "NWCUSBAP" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcAp_BuildNetworkNameList (relocs.txt from:0x0203e18c kind:load
 * to:0x020fe4c4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe4c4-0x020fe4d0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcApUsbNetworkName[12] = "NWCUSBAP";
