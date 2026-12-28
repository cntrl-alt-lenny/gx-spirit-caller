/* gDwcNetCheckReturnCodeKey (12 bytes, 4-aligned): string constant.
 * "returncd" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x02043134 kind:load
 * to:0x020feb3c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feb3c-0x020feb48.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckReturnCodeKey[12] = "returncd";
