/* gGpiProfileUnexpectedDataError (48 bytes, 4-aligned): string constant. "Unexpected data was received
 * from the server." (45 chars + NUL, zero-padded to 48 bytes (automatic from array size > literal
 * length)). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x02100900-0x02100930. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiProfileUnexpectedDataError[48] = "Unexpected data was received from the server.";
