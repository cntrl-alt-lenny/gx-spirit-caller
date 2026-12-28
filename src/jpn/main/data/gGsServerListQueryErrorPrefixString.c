#include "../../game/network_text.h"

/* gGsServerListQueryErrorPrefixString (16 bytes, 4-aligned): string constant. "Query Error: " (13
 * chars + NUL, zero-padded to 16 bytes (automatic from array size > literal length)). No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02101ca8-0x02101cb8.
 */
char gGsServerListQueryErrorPrefixString[16] = "Query Error: ";
