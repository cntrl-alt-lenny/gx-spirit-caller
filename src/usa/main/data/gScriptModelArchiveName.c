#include "../../game/data_strings.h"

/* gScriptModelArchiveName (4 bytes, 4-aligned): string constant. "ARC" (3 chars + NUL). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020c680c-0x020c6810. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gScriptModelArchiveName[4] = "ARC";
