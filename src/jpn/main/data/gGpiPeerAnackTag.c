/* gGpiPeerAnackTag (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\anack\\" (7 chars
 * + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x02100c40-0x02100c48. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerAnackTag[8] = "\\anack\\";
