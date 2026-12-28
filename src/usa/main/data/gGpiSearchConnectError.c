/* gGpiSearchConnectError (44 bytes, 4-aligned): string constant. "Could not connect to the search
 * manager." (40 chars + NUL, zero-padded to 44 bytes (automatic from array size > literal length)).
 * Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked
 * over 0x02100d80-0x02100dac. Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchConnectError[44] = "Could not connect to the search manager.";
