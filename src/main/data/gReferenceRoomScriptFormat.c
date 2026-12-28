#include "game/data_strings.h"

/* gReferenceRoomScriptFormat (28 bytes, 4-aligned): OS_SPrintf-style format string.
 * "/BSC/ACDM_KABAYAMA_%s.bysc" (26 chars + NUL, zero-padded to 28 bytes
 * (automatic from array size > literal length)).
 * Reader(s): ReferenceRoom_GetScriptPath (relocs.txt from:0x0201aa9c kind:load
 * to:0x020c5cc8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c5cc8-0x020c5ce4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gReferenceRoomScriptFormat[28] = "/BSC/ACDM_KABAYAMA_%s.bysc";
