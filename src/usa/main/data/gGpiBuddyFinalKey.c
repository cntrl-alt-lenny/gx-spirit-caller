/* gGpiBuddyFinalKey (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\final\\" (7 chars
 * + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020ffec0-0x020ffec8. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBuddyFinalKey[8] = "\\final\\";
