/* gGpiSearchSuggestionsDoneKey (8 bytes, 4-aligned): string constant.
 * "usdone" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205f834 kind:load
 * to:0x021010ac).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021010ac-0x021010b4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchSuggestionsDoneKey[8] = "usdone";
