/* gGpiUpdateProfileCommand (24 bytes, 4-aligned): GameSpy-style key/value protocol token.
 * "\\updatepro\\\\sesskey\\" (20 chars + NUL, zero-padded to 24 bytes (automatic from array size >
 * literal length)). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x021008cc-0x021008e4. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiUpdateProfileCommand[24] = "\\updatepro\\\\sesskey\\";
