/* gDwcHttpRootKey8Name (128 bytes, 4-aligned): string constant.
 * "ZA, Western Cape, Cape Town, Thawte Consulting cc, Certification Services
 * Division, Thawte Server CA, server-certs@thawte.com" (125 chars + NUL,
 * zero-padded to 128 bytes (automatic from array size > literal length)).
 * Reader(s): a DATA pointer table containing 0x020ff2e4 (relocs.txt
 * from:0x020ff2e4 kind:load to:0x020ff2f8) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff2f8-0x020ff378.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gDwcHttpRootKey8Name[128] = "ZA, Western Cape, Cape Town, Thawte Consulting cc, Certification Services Division, Thawte Server CA, server-certs@thawte.com";
