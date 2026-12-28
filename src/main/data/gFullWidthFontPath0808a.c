/* gFullWidthFontPath0808a (20 bytes, 4-aligned): string constant.
 * "font/fw_r0808a.bin" (18 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): a DATA pointer table containing 0x020c3ce0 (relocs.txt
 * from:0x020c3ce0 kind:load to:0x020c3dc0) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c3dc0-0x020c3dd4.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gFullWidthFontPath0808a[20] = "font/fw_r0808a.bin";
