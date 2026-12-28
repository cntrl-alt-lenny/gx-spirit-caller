/* gLanguageSuffix_Jpn (4 bytes, 4-aligned): string constant.
 * "JPN" (3 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020be77c (relocs.txt
 * from:0x020be77c kind:load to:0x020c6968) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6968-0x020c696c.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gLanguageSuffix_Jpn[4] = "JPN";
