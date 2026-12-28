/* gGpiSearchNickKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\nick\\" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205eaa8 kind:load
 * to:0x02100ec0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100ec0-0x02100ec8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchNickKey[8] = "\\nick\\";
