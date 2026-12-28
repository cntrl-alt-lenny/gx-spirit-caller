/* gDwcFriendKeyFormat (8 bytes, 4-aligned): OS_SPrintf-style format string. "%012llu" (7 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020ff9f0-0x020ff9f8. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcFriendKeyFormat[8] = "%012llu";
