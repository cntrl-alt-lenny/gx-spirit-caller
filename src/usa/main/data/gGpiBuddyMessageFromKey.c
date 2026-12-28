/* gGpiBuddyMessageFromKey (4 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\f\\" (3
 * chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fff50-0x020fff54. Not const: ground truth section is .data (delinks.txt);
 * matches this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBuddyMessageFromKey[4] = "\\f\\";
