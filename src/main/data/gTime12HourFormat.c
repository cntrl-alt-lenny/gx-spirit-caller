/* gTime12HourFormat (12 bytes, 4-aligned): string constant.
 * "%I:%M:%S %p" (11 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x02102874 (relocs.txt
 * from:0x02102874 kind:load to:0x02102964) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02102964-0x02102970.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gTime12HourFormat[12] = "%I:%M:%S %p";
