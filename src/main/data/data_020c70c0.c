/* data_020c70c0 (32 bytes, 4-aligned): string constant.
 * "/credit/staff_11.LZ5bg" (22 chars + NUL, zero-padded to 32 bytes
 * (automatic from array size > literal length)).
 * Reader(s): a DATA pointer table containing 0x020c7240 (relocs.txt
 * from:0x020c7240 kind:load to:0x020c70c0) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c70c0-0x020c70e0.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char data_020c70c0[32] = "/credit/staff_11.LZ5bg";
