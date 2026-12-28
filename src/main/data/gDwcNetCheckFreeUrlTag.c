/* gDwcNetCheckFreeUrlTag (12 bytes, 4-aligned): string constant.
 * "FREE url" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x0204315c kind:load
 * to:0x020feb5c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feb5c-0x020feb68.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckFreeUrlTag[12] = "FREE url";
