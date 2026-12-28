/* gSoundDirectory (8 bytes, 4-aligned): file/archive path string. "/sound/" (7 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020c3ec0-0x020c3ec8. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gSoundDirectory[8] = "/sound/";
