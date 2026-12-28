/* gGpIcqUinKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\icquin\\" (8 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a92c kind:load
 * to:0x0210088c); Gpi_SetProfileNumericField (relocs.txt from:0x0205ae08 kind:load
 * to:0x0210088c); Gpi_HandleProfileReply (relocs.txt from:0x0205b748 kind:load
 * to:0x0210088c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210088c-0x02100898.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpIcqUinKey[12] = "\\icquin\\";
