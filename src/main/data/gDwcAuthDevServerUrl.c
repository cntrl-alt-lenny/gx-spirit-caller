#include "game/network_text.h"

/* gDwcAuthDevServerUrl (36 bytes, 4-aligned): string constant.
 * "https://nas.dev.nintendowifi.net/ac" (35 chars + NUL).
 * Reader(s): Dwc_SelectAuthServer (relocs.txt from:0x02045934 kind:load
 * to:0x020ff8b8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff8b8-0x020ff8dc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthDevServerUrl[36] = "https://nas.dev.nintendowifi.net/ac";
