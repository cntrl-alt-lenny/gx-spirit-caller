/* gWhConnectedMessage (20 bytes, 4-aligned): string constant.
 * "Connect to Parent\n" (18 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Wh_OnChildEvent (relocs.txt from:0x0201ff1c kind:load
 * to:0x020c66f4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c66f4-0x020c6708.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhConnectedMessage[20] = "Connect to Parent\n";
