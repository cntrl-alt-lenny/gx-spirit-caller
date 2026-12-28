/* gDArrayCallbackAssertText (4 bytes, 4-aligned): string constant.
 * "fn" (2 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): DArray_FindByCallback (relocs.txt from:0x02053c9c kind:load
 * to:0x020ffb00); DArray_VisitItems (relocs.txt from:0x02053d08 kind:load
 * to:0x020ffb00).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffb00-0x020ffb04.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDArrayCallbackAssertText[4] = "fn";
