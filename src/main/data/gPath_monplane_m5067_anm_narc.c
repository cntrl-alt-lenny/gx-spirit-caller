/* gPath_monplane_m5067_anm_narc (28 bytes, 4-aligned): string constant.
 * "/monplane/m5067_anm.narc.LZ" (27 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020f4220 (relocs.txt
 * from:0x020f4220 kind:load to:0x020eb690) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020eb690-0x020eb6ac.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gPath_monplane_m5067_anm_narc[28] = "/monplane/m5067_anm.narc.LZ";
