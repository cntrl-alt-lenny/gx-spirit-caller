/* gPath_effect_e1100_d_narc (24 bytes, 4-aligned): string constant.
 * "/effect/e1100_d.narc.LZ" (23 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020de174 (relocs.txt
 * from:0x020de174 kind:load to:0x020d8db4) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020d8db4-0x020d8dcc.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gPath_effect_e1100_d_narc[24] = "/effect/e1100_d.narc.LZ";
