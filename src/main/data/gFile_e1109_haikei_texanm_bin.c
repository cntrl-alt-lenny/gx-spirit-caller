/* gFile_e1109_haikei_texanm_bin (24 bytes, 4-aligned): string constant.
 * "e1109_haikei_texanm.bin" (23 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020de2e4 (relocs.txt
 * from:0x020de2e4 kind:load to:0x020d9060) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020d9060-0x020d9078.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gFile_e1109_haikei_texanm_bin[24] = "e1109_haikei_texanm.bin";
