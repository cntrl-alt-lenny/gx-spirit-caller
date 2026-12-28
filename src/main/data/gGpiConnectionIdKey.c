/* gGpiConnectionIdKey (16 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\connectionid\\" (14 chars + NUL, zero-padded to 16 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Gpi_SetProfileNumericField (relocs.txt from:0x0205ae20 kind:load
 * to:0x02100978).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100978-0x02100988.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectionIdKey[16] = "\\connectionid\\";
