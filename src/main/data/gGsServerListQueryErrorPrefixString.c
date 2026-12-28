#include "game/network_text.h"

/* gGsServerListQueryErrorPrefixString (16 bytes, 4-aligned): string constant.
 * "Query Error: " (13 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): a DATA pointer table containing 0x02101d84 (relocs.txt
 * from:0x02101d84 kind:load to:0x02101d88) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101d88-0x02101d98.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gGsServerListQueryErrorPrefixString[16] = "Query Error: ";
