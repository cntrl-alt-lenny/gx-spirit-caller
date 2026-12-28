#include "../../game/network_text.h"

/* gDwcMatchPidKey (8 bytes, 4-aligned): string constant. "dwc_pid" (7 chars + NUL). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020ff8a0-0x020ff8a8. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchPidKey[8] = "dwc_pid";
