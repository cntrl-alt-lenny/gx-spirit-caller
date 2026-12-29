/* gGpiPeerWriteLengthKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\len\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_QueuePeerMessage (relocs.txt from:0x0205c544 kind:load
 * to:0x02100bb8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100bb8-0x02100bc0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerWriteLengthKey[8] = "\\len\\";
