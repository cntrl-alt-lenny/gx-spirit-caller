/* gCardLinkPath (20 bytes, 4-aligned): string constant.
 * "bin/CARD_Link.bin" (17 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Card_LoadLinks (relocs.txt from:0x0202b434 kind:load
 * to:0x020c6a74).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6a74-0x020c6a88.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardLinkPath[20] = "bin/CARD_Link.bin";
