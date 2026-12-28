#include "../../game/network_text.h"

/* gDwcHttpUrlScheme (8 bytes, 4-aligned): string constant. "http://" (7 chars + NUL). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020fe7b4-0x020fe7bc. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcHttpUrlScheme[8] = "http://";
