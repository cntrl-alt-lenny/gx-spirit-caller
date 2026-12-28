/* gDeckPath_SS0602 (16 bytes, 4-aligned): string constant.
 * "deck/SS0602.ydc" (15 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020b542c (relocs.txt
 * from:0x020b542c kind:load to:0x020c49f8) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c49f8-0x020c4a08.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gDeckPath_SS0602[16] = "deck/SS0602.ydc";
