/* gDwcAuthWorkAllocName (16 bytes, 4-aligned): string constant.
 * "ALLOC bmwork" (12 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): DwcAuth_ProcessReply (relocs.txt from:0x0203fe60 kind:load
 * to:0x020fe630).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe630-0x020fe640.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthWorkAllocName[16] = "ALLOC bmwork";
