/* gGpiPeerProfileIdKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\pid\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_HandlePeerAuth (relocs.txt from:0x0205d140 kind:load
 * to:0x02100d00); Gpi_UpdatePeerConnection (relocs.txt from:0x0205d494 kind:load
 * to:0x02100d00).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100d00-0x02100d08.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerProfileIdKey[8] = "\\pid\\";
