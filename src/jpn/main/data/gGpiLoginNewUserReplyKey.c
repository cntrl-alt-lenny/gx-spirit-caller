/* gGpiLoginNewUserReplyKey (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\nur\\" (5
 * chars + NUL, zero-padded to 8 bytes (automatic from array size > literal length)). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02100334-0x0210033c. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginNewUserReplyKey[8] = "\\nur\\";
