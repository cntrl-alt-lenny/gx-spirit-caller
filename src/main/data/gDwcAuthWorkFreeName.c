/* gDwcAuthWorkFreeName (12 bytes, 4-aligned): string constant.
 * "FREE bmwork" (11 chars + NUL).
 * Reader(s): DwcAuth_ProcessReply (relocs.txt from:0x0203fe6c kind:load
 * to:0x020fe640).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe640-0x020fe64c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthWorkFreeName[12] = "FREE bmwork";
