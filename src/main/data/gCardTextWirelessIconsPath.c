/* gCardTextWirelessIconsPath (28 bytes, 4-aligned): file/archive path string.
 * "/Duel2D/wl_icons16.LZ5bg" (24 chars + NUL, zero-padded to 28 bytes
 * (automatic from array size > literal length)).
 * Reader(s): CardText_SetVisible (relocs.txt from:0x0202cc88 kind:load
 * to:0x020c6cdc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6cdc-0x020c6cf8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardTextWirelessIconsPath[28] = "/Duel2D/wl_icons16.LZ5bg";
