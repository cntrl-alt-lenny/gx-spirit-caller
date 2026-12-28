#include "game/data_strings.h"

/* gScriptModelArchiveName (4 bytes, 4-aligned): string constant.
 * "ARC" (3 chars + NUL).
 * Reader(s): Script_LoadModel (relocs.txt from:0x020264e0 kind:load
 * to:0x020c68ec); Script_LoadModelAnimation (relocs.txt from:0x02026d48 kind:load
 * to:0x020c68ec).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c68ec-0x020c68f0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gScriptModelArchiveName[4] = "ARC";
