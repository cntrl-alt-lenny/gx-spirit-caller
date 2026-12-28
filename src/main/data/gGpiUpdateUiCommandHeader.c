/* gGpiUpdateUiCommandHeader (20 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\updateui\\\\sesskey\\" (19 chars + NUL).
 * Reader(s): Gpi_FlushProfileUpdates (relocs.txt from:0x0205af8c kind:load
 * to:0x021009c4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021009c4-0x021009d8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiUpdateUiCommandHeader[20] = "\\updateui\\\\sesskey\\";
