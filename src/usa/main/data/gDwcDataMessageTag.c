#include "../../game/network_text.h"

/* gDwcDataMessageTag (4 bytes, 4-aligned): string constant. "DT" (2 chars + NUL, zero-padded to 4
 * bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x020ff9b8-0x020ff9bc. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gDwcDataMessageTag[4] = "DT";
