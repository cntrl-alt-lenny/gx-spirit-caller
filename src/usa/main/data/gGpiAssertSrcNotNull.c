#include "../../game/network_text.h"

/* gGpiAssertSrcNotNull (12 bytes, 4-aligned): string constant. "src != NULL" (11 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x02101268-0x02101274. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiAssertSrcNotNull[12] = "src != NULL";
