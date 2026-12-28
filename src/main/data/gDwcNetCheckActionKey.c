/* gDwcNetCheckActionKey (8 bytes, 4-aligned): string constant.
 * "action" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x02043104 kind:load
 * to:0x020feaec).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feaec-0x020feaf4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckActionKey[8] = "action";
