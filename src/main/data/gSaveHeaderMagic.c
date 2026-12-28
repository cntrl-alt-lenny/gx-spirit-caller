#include "game/data_strings.h"

/* gSaveHeaderMagic (12 bytes, 4-aligned): string constant.
 * "YuGiOhSS" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Save_CheckBackup (relocs.txt from:0x0200853c kind:load
 * to:0x020c3f94).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c3f94-0x020c3fa0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gSaveHeaderMagic[12] = "YuGiOhSS";
