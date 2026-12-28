/* gGt2MessageFileName (16 bytes, 4-aligned): string constant.
 * "gt2Message.c" (12 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gt2_SendLastQueuedMessage (relocs.txt from:0x02062ee4 kind:load
 * to:0x02101544).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101544-0x02101554.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2MessageFileName[16] = "gt2Message.c";
