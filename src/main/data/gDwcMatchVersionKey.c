#include "game/network_text.h"

/* gDwcMatchVersionKey (12 bytes, 4-aligned): string constant.
 * "dwc_mver" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcMatch_CheckServerFields (relocs.txt from:0x0204b278 kind:load
 * to:0x020ff9b8); DwcMatch_FormatSearchFilter (relocs.txt from:0x0204f0a4 kind:load
 * to:0x020ff9b8); DwcMatch_ConfigureMatch (relocs.txt from:0x0204f3b8 kind:load
 * to:0x020ff9b8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff9b8-0x020ff9c4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchVersionKey[12] = "dwc_mver";
