/* gGpiPeerMessageTypeKey (4 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\m\\" (3
 * chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fffcc-0x020fffd0. Not const: ground truth section is .data (delinks.txt);
 * matches this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerMessageTypeKey[4] = "\\m\\";
