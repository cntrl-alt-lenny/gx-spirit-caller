#include "../../game/network_text.h"

/* gDwcReleaseServerUrl (32 bytes, 4-aligned): string constant. "https://nas.nintendowifi.net/ac" (31
 * chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff7fc-0x020ff81c. Not const: ground truth section is .data (delinks.txt);
 * matches this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcReleaseServerUrl[32] = "https://nas.nintendowifi.net/ac";
