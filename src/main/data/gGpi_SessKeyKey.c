/* gGpi_SessKeyKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\sesskey\\" (9 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gp_SetStatus (relocs.txt from:0x02055644 kind:load
 * to:0x020ffc40); Gp_RequestBuddy (relocs.txt from:0x02055bf4 kind:load
 * to:0x020ffc40).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffc40-0x020ffc4c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpi_SessKeyKey[12] = "\\sesskey\\";
