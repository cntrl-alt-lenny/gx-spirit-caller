/* gGpiPeerLogNamePt (4 bytes, 4-aligned): string constant.
 * "PT" (2 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): Gpi_SendPeerBytes (relocs.txt from:0x02057e5c kind:load
 * to:0x021001f0); Gpi_SendPeerChar (relocs.txt from:0x02057f38 kind:load
 * to:0x021001f0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021001f0-0x021001f4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerLogNamePt[4] = "PT";
