/* data_020c5ad0 (8 bytes, 4-aligned): string constant.
 * "GETOUT" (6 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): a DATA pointer table containing 0x020b5b54 (relocs.txt
 * from:0x020b5b54 kind:load to:0x020c5ad0) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count; a DATA pointer table
 * containing 0x020b5b7c (relocs.txt from:0x020b5b7c kind:load to:0x020c5ad0)
 * -- invisible to the pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c5ad0-0x020c5ad8.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char data_020c5ad0[8] = "GETOUT";
