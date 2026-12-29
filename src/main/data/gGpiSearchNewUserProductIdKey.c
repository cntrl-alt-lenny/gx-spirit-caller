/* gGpiSearchNewUserProductIdKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\productID\\" (11 chars + NUL).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205eae0 kind:load
 * to:0x02100f50).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100f50-0x02100f5c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchNewUserProductIdKey[12] = "\\productID\\";
