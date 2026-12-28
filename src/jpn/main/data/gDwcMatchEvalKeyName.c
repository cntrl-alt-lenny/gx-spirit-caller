#include "../../game/network_text.h"

/* gDwcMatchEvalKeyName (12 bytes, 4-aligned): string constant. "dwc_eval" (8 chars + NUL, zero-padded
 * to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this
 * span (plain text, not pointers) -- relocs.txt cross-checked over 0x020ff894-0x020ff8a0. Not const:
 * ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchEvalKeyName[12] = "dwc_eval";
