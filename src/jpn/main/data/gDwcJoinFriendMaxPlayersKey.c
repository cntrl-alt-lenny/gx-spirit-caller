/* gDwcJoinFriendMaxPlayersKey (4 bytes, 4-aligned): string constant. "SCM" (3 chars + NUL). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020ff838-0x020ff83c. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcJoinFriendMaxPlayersKey[4] = "SCM";
