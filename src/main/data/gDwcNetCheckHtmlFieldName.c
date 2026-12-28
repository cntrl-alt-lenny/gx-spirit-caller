/* gDwcNetCheckHtmlFieldName (8 bytes, 4-aligned): string constant.
 * "HTML" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x0204312c kind:load
 * to:0x020feb34).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feb34-0x020feb3c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckHtmlFieldName[8] = "HTML";
