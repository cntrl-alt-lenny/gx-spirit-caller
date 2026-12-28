/* gPath_effect_e1138_t2_01_narc (28 bytes, 4-aligned): string constant.
 * "/effect/e1138_t2_01.narc.LZ" (27 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020de828 (relocs.txt
 * from:0x020de828 kind:load to:0x020d9abc) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020d9abc-0x020d9ad8.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gPath_effect_e1138_t2_01_narc[28] = "/effect/e1138_t2_01.narc.LZ";
