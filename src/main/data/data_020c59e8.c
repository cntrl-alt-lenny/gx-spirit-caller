/* data_020c59e8 (4 bytes, 4-aligned): string constant.
 * "1ST" (3 chars + NUL).
 * Reader(s): a DATA pointer table containing 0x020b5abc (relocs.txt
 * from:0x020b5abc kind:load to:0x020c59e8) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count; a DATA pointer table
 * containing 0x020b5b34 (relocs.txt from:0x020b5b34 kind:load to:0x020c59e8)
 * -- invisible to the pre-cm-restock-carve-10 function-only reader count; a
 * DATA pointer table containing 0x020b5b5c (relocs.txt from:0x020b5b5c
 * kind:load to:0x020c59e8) -- invisible to the pre-cm-restock-carve-10
 * function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c59e8-0x020c59ec.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char data_020c59e8[4] = "1ST";
