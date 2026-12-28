/* gGpiUserIdKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\userid\\" (8 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_HandleLoginReply (relocs.txt from:0x020590b4 kind:load
 * to:0x0210041c); Gpi_AppendLoginRequest (relocs.txt from:0x02059718 kind:load
 * to:0x0210041c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210041c-0x02100428.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiUserIdKey[12] = "\\userid\\";
