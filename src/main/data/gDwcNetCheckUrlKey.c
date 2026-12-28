/* gDwcNetCheckUrlKey (4 bytes, 4-aligned): string constant.
 * "url" (3 chars + NUL).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x02043138 kind:load
 * to:0x020feb48).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feb48-0x020feb4c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckUrlKey[4] = "url";
