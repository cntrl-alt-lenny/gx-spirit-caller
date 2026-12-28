/* gGpiProfileFinalKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\final\\" (7 chars + NUL).
 * Reader(s): Gpi_AppendProfileRequest (relocs.txt from:0x0205a188 kind:load
 * to:0x021007bc); Gpi_FlushProfileUpdates (relocs.txt from:0x0205af88 kind:load
 * to:0x021007bc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021007bc-0x021007c4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiProfileFinalKey[8] = "\\final\\";
