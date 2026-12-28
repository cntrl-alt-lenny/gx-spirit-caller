/* gGpiNewProfileReplyIdKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\profileid\\" (11 chars + NUL).
 * Reader(s): Gpi_HandleNewProfileReply (relocs.txt from:0x0205d93c kind:load
 * to:0x02100dc4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100dc4-0x02100dd0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiNewProfileReplyIdKey[12] = "\\profileid\\";
