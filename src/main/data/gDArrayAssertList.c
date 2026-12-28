/* gDArrayAssertList (12 bytes, 4-aligned): string constant.
 * "array->list" (11 chars + NUL).
 * Reader(s): DArray_CreateArray (relocs.txt from:0x02054288 kind:load
 * to:0x020ffb70); DArray_GrowArray (relocs.txt from:0x0205430c kind:load
 * to:0x020ffb70).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffb70-0x020ffb7c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDArrayAssertList[12] = "array->list";
