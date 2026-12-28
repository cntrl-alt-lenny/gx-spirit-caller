/* gPath_monplane_basic_guard_6_narc (32 bytes, 4-aligned): string constant.
 * "/monplane/basic_guard_6.narc.LZ" (31 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020f7794 (relocs.txt
 * from:0x020f7794 kind:load to:0x020f093c) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020f093c-0x020f095c.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gPath_monplane_basic_guard_6_narc[32] = "/monplane/basic_guard_6.narc.LZ";
