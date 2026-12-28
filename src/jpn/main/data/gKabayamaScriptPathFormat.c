#include "../../game/data_strings.h"

/* gKabayamaScriptPathFormat (32 bytes, 4-aligned): OS_SPrintf-style format string.
 * "/BSC/ACDM_KABAYAMA_%s%d.bysc" (28 chars + NUL, zero-padded to 32 bytes (automatic from array size >
 * literal length)). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x020c5bc8-0x020c5be8. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gKabayamaScriptPathFormat[32] = "/BSC/ACDM_KABAYAMA_%s%d.bysc";
