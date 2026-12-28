/* gGpiLoginUserFormat (8 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%s@%s" (5 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): Gpi_HandleLoginReply (relocs.txt from:0x020590d8 kind:load
 * to:0x02100490); Gpi_AppendLoginRequest (relocs.txt from:0x020596f4 kind:load
 * to:0x02100490).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100490-0x02100498.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginUserFormat[8] = "%s@%s";
