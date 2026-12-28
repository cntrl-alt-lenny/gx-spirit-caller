/* gGt2MessageLengthAssertText (8 bytes, 4-aligned): string constant.
 * "len > 0" (7 chars + NUL).
 * Reader(s): Gt2_SendLastQueuedMessage (relocs.txt from:0x02062ee0 kind:load
 * to:0x0210153c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210153c-0x02101544.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2MessageLengthAssertText[8] = "len > 0";
