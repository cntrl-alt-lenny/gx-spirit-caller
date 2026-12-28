/* gGpiLoginReplyTag (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\lc\\2" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_HandleLoginReply (relocs.txt from:0x020590c0 kind:load
 * to:0x02100464).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100464-0x0210046c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginReplyTag[8] = "\\lc\\2";
