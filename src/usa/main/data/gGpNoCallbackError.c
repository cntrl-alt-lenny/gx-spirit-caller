/* gGpNoCallbackError (16 bytes, 4-aligned): string constant. "No callback." (12 chars + NUL, zero-
 * padded to 16 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020ffb74-0x020ffb84. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGpNoCallbackError[16] = "No callback.";
