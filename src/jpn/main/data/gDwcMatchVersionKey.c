#include "../../game/network_text.h"

/* gDwcMatchVersionKey (12 bytes, 4-aligned): string constant. "dwc_mver" (8 chars + NUL, zero-padded
 * to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this
 * span (plain text, not pointers) -- relocs.txt cross-checked over 0x020ff8d8-0x020ff8e4. Not const:
 * ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchVersionKey[12] = "dwc_mver";
