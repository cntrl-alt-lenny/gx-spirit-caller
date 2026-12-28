/* gGt2AuthKey (36 bytes, 4-aligned): string constant.
 * "3b8dd8995f7c40a9a5c5b7dd5b481341" (32 chars + NUL, zero-padded to 36
 * bytes (automatic from array size > literal length)).
 * Reader(s): Gt2_BuildAuthReply (relocs.txt from:0x02061140 kind:load
 * to:0x021013f8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021013f8-0x0210141c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2AuthKey[36] = "3b8dd8995f7c40a9a5c5b7dd5b481341";
