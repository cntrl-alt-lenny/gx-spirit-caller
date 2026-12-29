/* gDwcHttpRootKey4Name (52 bytes, 4-aligned): string constant.
 * "BE, GlobalSign nv-sa, Root CA, GlobalSign Root CA" (49 chars + NUL,
 * zero-padded to 52 bytes (automatic from array size > literal length)).
 * Reader(s): a DATA pointer table containing 0x020fec94 (relocs.txt
 * from:0x020fec94 kind:load to:0x020feca8) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feca8-0x020fecdc.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gDwcHttpRootKey4Name[52] = "BE, GlobalSign nv-sa, Root CA, GlobalSign Root CA";
