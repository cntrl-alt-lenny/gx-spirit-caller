/* gGpFileName (8 bytes, 4-aligned): string constant.
 * "gp.c" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): Gp_GetBuddyStatus (relocs.txt from:0x020558f4 kind:load
 * to:0x020ffcfc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffcfc-0x020ffd04.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpFileName[8] = "gp.c";
