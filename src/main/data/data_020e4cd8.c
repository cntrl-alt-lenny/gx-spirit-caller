/* data_020e4cd8 (24 bytes, 4-aligned): string constant.
 * "/monmodel/m5496.narc.LZ" (23 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020e5794 (relocs.txt
 * from:0x020e5794 kind:load to:0x020e4cd8) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020e4cd8-0x020e4cf0.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char data_020e4cd8[24] = "/monmodel/m5496.narc.LZ";
