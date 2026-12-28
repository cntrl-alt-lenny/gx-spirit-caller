/* gGpiGameNameKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\gamename\\" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_AppendNewUserRequest (relocs.txt from:0x02059368 kind:load
 * to:0x0210054c); Gpi_AppendLoginRequest (relocs.txt from:0x02059730 kind:load
 * to:0x0210054c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210054c-0x02100558.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiGameNameKey[12] = "\\gamename\\";
