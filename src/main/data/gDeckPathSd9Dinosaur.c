/* gDeckPathSd9Dinosaur (24 bytes, 4-aligned): string constant.
 * "deck/SD9_DINOSAUR.ydc" (21 chars + NUL, zero-padded to 24 bytes (automatic
 * from array size > literal length)).
 * Reader(s): a DATA pointer table containing 0x020c4f1c (relocs.txt
 * from:0x020c4f1c kind:load to:0x020c5868) -- invisible to the
 * pre-cm-restock-carve-10 function-only reader count.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c5868-0x020c5880.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 * cm-restock-carve-10: newly visible because analyze_symbols.build_call_graph
 * now attributes a load reloc whose source is inside another DATA symbol (not
 * just a function) -- see edges_load_from_data.
 */
char gDeckPathSd9Dinosaur[24] = "deck/SD9_DINOSAUR.ydc";
