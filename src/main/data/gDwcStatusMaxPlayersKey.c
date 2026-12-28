/* gDwcStatusMaxPlayersKey (4 bytes, 4-aligned): string constant.
 * "SCM" (3 chars + NUL).
 * Reader(s): DwcFriends_GetFriendStatus (relocs.txt from:0x020498bc kind:load
 * to:0x020ff960).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff960-0x020ff964.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcStatusMaxPlayersKey[4] = "SCM";
