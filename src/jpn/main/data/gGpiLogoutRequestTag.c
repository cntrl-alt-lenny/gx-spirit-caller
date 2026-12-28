/* gGpiLogoutRequestTag (20 bytes, 4-aligned): GameSpy-style key/value protocol token.
 * "\\logout\\\\sesskey\\" (17 chars + NUL, zero-padded to 20 bytes (automatic from array size >
 * literal length)). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x02100270-0x02100284. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiLogoutRequestTag[20] = "\\logout\\\\sesskey\\";
