/* gGpiBuddyMessageParseError (32 bytes, 4-aligned): string constant. "Error parsing buddy message."
 * (28 chars + NUL, zero-padded to 32 bytes (automatic from array size > literal length)). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02100c74-0x02100c94. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBuddyMessageParseError[32] = "Error parsing buddy message.";
