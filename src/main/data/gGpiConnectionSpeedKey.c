/* gGpiConnectionSpeedKey (20 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\connectionspeed\\" (17 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Gpi_SetProfileNumericField (relocs.txt from:0x0205ae24 kind:load
 * to:0x02100988).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100988-0x0210099c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectionSpeedKey[20] = "\\connectionspeed\\";
