/* gDwcNetCheckWaitKey (8 bytes, 4-aligned): string constant.
 * "wait" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x02043140 kind:load
 * to:0x020feb54).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feb54-0x020feb5c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckWaitKey[8] = "wait";
