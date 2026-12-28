#include "game/data_strings.h"

/* gModelPathFormat (8 bytes, 4-aligned): OS_SPrintf-style format string.
 * "ARC:/%s" (7 chars + NUL).
 * Reader(s): Script_LoadModel (relocs.txt from:0x020264ec kind:load
 * to:0x020c68f0); Script_LoadModelAnimation (relocs.txt from:0x02026d4c kind:load
 * to:0x020c68f0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c68f0-0x020c68f8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gModelPathFormat[8] = "ARC:/%s";
