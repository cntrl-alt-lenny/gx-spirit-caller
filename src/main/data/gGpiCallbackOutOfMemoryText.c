/* gGpiCallbackOutOfMemoryText (16 bytes, 4-aligned): string constant.
 * "Out of memory." (14 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_QueueCallback (relocs.txt from:0x020585d0 kind:load
 * to:0x021002a4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021002a4-0x021002b4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiCallbackOutOfMemoryText[16] = "Out of memory.";
