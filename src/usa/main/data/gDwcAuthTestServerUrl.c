#include "../../game/network_text.h"

/* gDwcAuthTestServerUrl (40 bytes, 4-aligned): string constant. "https://nas.test.nintendowifi.net/ac"
 * (36 chars + NUL, zero-padded to 40 bytes (automatic from array size > literal length)). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020ff7b0-0x020ff7d8. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthTestServerUrl[40] = "https://nas.test.nintendowifi.net/ac";
