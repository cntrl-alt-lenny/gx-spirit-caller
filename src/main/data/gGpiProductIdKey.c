/* gGpiProductIdKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\productid\\" (11 chars + NUL).
 * Reader(s): Gpi_AppendNewUserRequest (relocs.txt from:0x02059364 kind:load
 * to:0x02100540); Gpi_AppendLoginRequest (relocs.txt from:0x0205972c kind:load
 * to:0x02100540).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100540-0x0210054c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiProductIdKey[12] = "\\productid\\";
