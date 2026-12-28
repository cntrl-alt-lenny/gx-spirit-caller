#include "../../game/network_text.h"

/* gGsTickAssertText (32 bytes, 4-aligned): string constant. "OS_IsTickAvailable() == TRUE" (28 chars +
 * NUL, zero-padded to 32 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020ffaf8-0x020ffb18. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsTickAssertText[32] = "OS_IsTickAvailable() == TRUE";
