/* gGpiSearchHostErrorText (48 bytes, 4-aligned): string constant. "Could not resolve search mananger
 * host name." (44 chars + NUL, zero-padded to 48 bytes (automatic from array size > literal length)).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x02101064-0x02101094. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchHostErrorText[48] = "Could not resolve search mananger host name.";
