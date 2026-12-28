#include "game/network_text.h"

/* gDwcReleaseServerUrl (32 bytes, 4-aligned): string constant.
 * "https://nas.nintendowifi.net/ac" (31 chars + NUL).
 * Reader(s): Dwc_SelectAuthServer (relocs.txt from:0x02045938 kind:load
 * to:0x020ff8dc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff8dc-0x020ff8fc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcReleaseServerUrl[32] = "https://nas.nintendowifi.net/ac";
