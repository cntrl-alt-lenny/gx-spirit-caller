/* gGpiPeerOutputBufferAssertText (36 bytes, 4-aligned): string constant.
 * "peer->outputBuffer.buffer != NULL" (33 chars + NUL, zero-padded to 36
 * bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_SendPeerBytes (relocs.txt from:0x02057e54 kind:load
 * to:0x021001cc); Gpi_SendPeerChar (relocs.txt from:0x02057f30 kind:load
 * to:0x021001cc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021001cc-0x021001f0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerOutputBufferAssertText[36] = "peer->outputBuffer.buffer != NULL";
