/* gCardFileNameGod (4 bytes, 4-aligned): string constant.
 * "god" (3 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020be9dc (relocs.txt
 * from:0x020be9dc kind:load to:0x020c6b90) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count; a DATA pointer table
 * containing 0x020beacc (relocs.txt from:0x020beacc kind:load to:0x020c6b90)
 * -- invisible to the pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6b90-0x020c6b94.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gCardFileNameGod[4] = "god";
