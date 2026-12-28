/* gGpiI1Key (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\i1\\" (4 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a96c kind:load
 * to:0x02100904); Gpi_SetProfileNumericField (relocs.txt from:0x0205ae44 kind:load
 * to:0x02100904); Gpi_HandleProfileReply (relocs.txt from:0x0205b794 kind:load
 * to:0x02100904).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100904-0x0210090c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiI1Key[8] = "\\i1\\";
