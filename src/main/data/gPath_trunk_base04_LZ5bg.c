/* gPath_trunk_base04_LZ5bg (20 bytes, 4-aligned): string constant.
 * "/trunk/base04.LZ5bg" (19 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020fa940 (relocs.txt
 * from:0x020fa940 kind:load to:0x020fa48c) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fa48c-0x020fa4a0.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gPath_trunk_base04_LZ5bg[20] = "/trunk/base04.LZ5bg";
