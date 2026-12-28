/* gGt2SocketAssertText (8 bytes, 4-aligned): string constant.
 * "socket" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gt2_HandleUnknownSender (relocs.txt from:0x02061664 kind:load
 * to:0x021014dc); Gt2_NotifyPacket (relocs.txt from:0x02061790 kind:load
 * to:0x021014dc); Gt2_NotifySocketError (relocs.txt from:0x02061f18 kind:load
 * to:0x021014dc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021014dc-0x021014e4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2SocketAssertText[8] = "socket";
