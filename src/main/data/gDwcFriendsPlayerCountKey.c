/* gDwcFriendsPlayerCountKey (4 bytes, 4-aligned): string constant.
 * "SCN" (3 chars + NUL).
 * Reader(s): DwcFriends_GetFriendStatus (relocs.txt from:0x020498c0 kind:load
 * to:0x020ff964).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff964-0x020ff968.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcFriendsPlayerCountKey[4] = "SCN";
