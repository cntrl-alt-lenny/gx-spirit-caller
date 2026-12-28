/* gGt2SocketConnectionAssertText (24 bytes, 4-aligned): string constant.
 * "socket && connection" (20 chars + NUL, zero-padded to 24 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Gt2_NotifyConnectionAttempt (relocs.txt from:0x02061e80 kind:load
 * to:0x02101500).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101500-0x02101518.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2SocketConnectionAssertText[24] = "socket && connection";
