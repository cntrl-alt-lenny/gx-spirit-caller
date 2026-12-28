/* gGpiNumBuddiesAssertText (44 bytes, 4-aligned): string constant.
 * "iconnection->profileList.numBuddies >= 0" (40 chars + NUL, zero-padded
 * to 44 bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_DeleteBuddy (relocs.txt from:0x02056a2c kind:load
 * to:0x020fffc0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fffc0-0x020fffec.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiNumBuddiesAssertText[44] = "iconnection->profileList.numBuddies >= 0";
