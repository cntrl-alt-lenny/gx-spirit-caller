/* gGpiFromProfileIdKey (16 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\fromprofileid\\" (15 chars + NUL).
 * Reader(s): Gpi_AppendBuddyAuthorisation (relocs.txt from:0x020577cc kind:load
 * to:0x0210008c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210008c-0x0210009c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiFromProfileIdKey[16] = "\\fromprofileid\\";
