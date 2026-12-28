#include "game/network_text.h"

/* gGsHexByteFormat (8 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%02x" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): Gs_FormatHex16 (relocs.txt from:0x020548f0 kind:load
 * to:0x020ffbcc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffbcc-0x020ffbd4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsHexByteFormat[8] = "%02x";
