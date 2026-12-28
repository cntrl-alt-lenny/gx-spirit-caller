#include "game/network_text.h"

/* gDwcMatchNumPlayersKey (12 bytes, 4-aligned): string constant.
 * "numplayers" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): DwcMatch_CheckServerFields (relocs.txt from:0x0204b268 kind:load
 * to:0x020ff988).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff988-0x020ff994.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchNumPlayersKey[12] = "numplayers";
