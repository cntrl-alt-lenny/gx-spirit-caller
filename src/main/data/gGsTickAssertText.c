#include "game/network_text.h"

/* gGsTickAssertText (32 bytes, 4-aligned): string constant.
 * "OS_IsTickAvailable() == TRUE" (28 chars + NUL, zero-padded to 32 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Gs_GetSeconds (relocs.txt from:0x02054bec kind:load
 * to:0x020ffbd8); Gs_GetMilliseconds (relocs.txt from:0x0205537c kind:load
 * to:0x020ffbd8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffbd8-0x020ffbf8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsTickAssertText[32] = "OS_IsTickAvailable() == TRUE";
