#include "game/data_strings.h"

/* gDefaultOwnerName (4 bytes, 4-aligned): string constant.
 * "?" (1 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): Save_SetOwnerName (relocs.txt from:0x02007e88 kind:load
 * to:0x020c3f90).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c3f90-0x020c3f94.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDefaultOwnerName[4] = "?";
