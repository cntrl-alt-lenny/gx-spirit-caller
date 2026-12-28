/* gGpiSearchReadErrorMessage (44 bytes, 4-aligned): string constant. "There was an error reading from
 * the server." (43 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers)
 * -- relocs.txt cross-checked over 0x02100ec8-0x02100ef4. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchReadErrorMessage[44] = "There was an error reading from the server.";
