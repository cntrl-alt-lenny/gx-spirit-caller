#include "../../game/network_text.h"

/* gDwcAuthDevServerUrl (36 bytes, 4-aligned): string constant. "https://nas.dev.nintendowifi.net/ac"
 * (35 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x020ff7d8-0x020ff7fc. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthDevServerUrl[36] = "https://nas.dev.nintendowifi.net/ac";
