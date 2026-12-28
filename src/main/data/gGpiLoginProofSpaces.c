/* gGpiLoginProofSpaces (52 bytes, 4-aligned): string constant.
 * "                                                " (48 chars + NUL,
 * zero-padded to 52 bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_HandleLoginReply (relocs.txt from:0x020590e0 kind:load
 * to:0x021004a8); Gpi_AppendLoginRequest (relocs.txt from:0x020596fc kind:load
 * to:0x021004a8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021004a8-0x021004dc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginProofSpaces[52] = "                                                ";
