/* gGpiPreferredNickKey (16 bytes, 4-aligned): GameSpy-style key/value protocol token.
 * "\\preferrednick\\" (15 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x02100ea0-0x02100eb0. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiPreferredNickKey[16] = "\\preferrednick\\";
