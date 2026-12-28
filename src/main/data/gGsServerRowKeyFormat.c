#include "game/network_text.h"

/* gGsServerRowKeyFormat (8 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%s%d" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): GsServer_ParseGroupedFields (relocs.txt from:0x02068808 kind:load
 * to:0x02101d54).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101d54-0x02101d5c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsServerRowKeyFormat[8] = "%s%d";
