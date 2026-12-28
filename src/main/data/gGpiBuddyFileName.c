/* gGpiBuddyFileName (12 bytes, 4-aligned): string constant.
 * "gpiBuddy.c" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_DeleteBuddy (relocs.txt from:0x02056a24 kind:load
 * to:0x020fffb4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fffb4-0x020fffc0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBuddyFileName[12] = "gpiBuddy.c";
