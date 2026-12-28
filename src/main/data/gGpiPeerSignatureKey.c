/* gGpiPeerSignatureKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\sig\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_HandlePeerAuth (relocs.txt from:0x0205d148 kind:load
 * to:0x02100d10); Gpi_UpdatePeerConnection (relocs.txt from:0x0205d49c kind:load
 * to:0x02100d10).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100d10-0x02100d18.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerSignatureKey[8] = "\\sig\\";
