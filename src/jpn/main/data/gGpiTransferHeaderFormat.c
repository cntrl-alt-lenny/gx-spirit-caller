/* gGpiTransferHeaderFormat (20 bytes, 4-aligned): OS_SPrintf-style format string. "\\m\\%d\\xfer\\%d
 * %u %u" (19 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x02100ab0-0x02100ac4. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiTransferHeaderFormat[20] = "\\m\\%d\\xfer\\%d %u %u";
