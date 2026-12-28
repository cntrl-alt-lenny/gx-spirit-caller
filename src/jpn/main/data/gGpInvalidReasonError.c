/* gGpInvalidReasonError (16 bytes, 4-aligned): string constant. "Invalid reason." (15 chars + NUL).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x020ffc24-0x020ffc34. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpInvalidReasonError[16] = "Invalid reason.";
