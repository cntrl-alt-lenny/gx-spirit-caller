#include "../../game/network_text.h"

/* gDwcMatchMaxPlayersKey (12 bytes, 4-aligned): string constant. "maxplayers" (10 chars + NUL, zero-
 * padded to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020ff8b4-0x020ff8c0. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchMaxPlayersKey[12] = "maxplayers";
