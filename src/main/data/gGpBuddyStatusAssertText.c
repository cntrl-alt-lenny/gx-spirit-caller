/* gGpBuddyStatusAssertText (12 bytes, 4-aligned): string constant.
 * "buddyStatus" (11 chars + NUL).
 * Reader(s): Gp_GetBuddyStatus (relocs.txt from:0x020558f0 kind:load
 * to:0x020ffcf0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffcf0-0x020ffcfc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpBuddyStatusAssertText[12] = "buddyStatus";
