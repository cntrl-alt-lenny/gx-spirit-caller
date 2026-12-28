/* gDwcNetCheckHttpResultKey (12 bytes, 4-aligned): string constant.
 * "httpresult" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x020430ec kind:load
 * to:0x020feac0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feac0-0x020feacc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckHttpResultKey[12] = "httpresult";
