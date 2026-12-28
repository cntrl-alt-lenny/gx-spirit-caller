/* gGpiLoginUnexpectedDataError (48 bytes, 4-aligned): string constant. "Unexpected data was received
 * from the server." (45 chars + NUL, zero-padded to 48 bytes (automatic from array size > literal
 * length)). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x021002f8-0x02100328. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginUnexpectedDataError[48] = "Unexpected data was received from the server.";
