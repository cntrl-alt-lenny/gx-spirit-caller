/* gFile_f_magic_4339_mdlanm_bin (24 bytes, 4-aligned): string constant.
 * "f_magic_4339_mdlanm.bin" (23 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020dee60 (relocs.txt
 * from:0x020dee60 kind:load to:0x020da38c) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020da38c-0x020da3a4.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gFile_f_magic_4339_mdlanm_bin[24] = "f_magic_4339_mdlanm.bin";
