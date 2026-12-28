#include "game/network_text.h"

/* gDwcMatchEvalKeyName (12 bytes, 4-aligned): string constant.
 * "dwc_eval" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcMatch_PromoteWeightedServer (relocs.txt from:0x0204a2e8 kind:load
 * to:0x020ff974); DwcMatch_FilterServers (relocs.txt from:0x0204a4e8 kind:load
 * to:0x020ff974); DwcMatch_ConfigureMatch (relocs.txt from:0x0204f3bc kind:load
 * to:0x020ff974).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff974-0x020ff980.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchEvalKeyName[12] = "dwc_eval";
