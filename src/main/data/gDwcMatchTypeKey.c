#include "game/network_text.h"

/* gDwcMatchTypeKey (12 bytes, 4-aligned): string constant.
 * "dwc_mtype" (9 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcMatch_CheckServerFields (relocs.txt from:0x0204b270 kind:load
 * to:0x020ff9a0); DwcMatch_FormatSearchFilter (relocs.txt from:0x0204f098 kind:load
 * to:0x020ff9a0); DwcMatch_ConfigureMatch (relocs.txt from:0x0204f3b0 kind:load
 * to:0x020ff9a0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff9a0-0x020ff9ac.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchTypeKey[12] = "dwc_mtype";
