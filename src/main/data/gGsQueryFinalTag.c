#include "game/network_text.h"

/* gGsQueryFinalTag (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\final\\" (7 chars + NUL).
 * Reader(s): GsQuery_HandleTextReply (relocs.txt from:0x02067f38 kind:load
 * to:0x02101d20).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101d20-0x02101d28.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsQueryFinalTag[8] = "\\final\\";
