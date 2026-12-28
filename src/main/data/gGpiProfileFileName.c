/* gGpiProfileFileName (16 bytes, 4-aligned): string constant.
 * "gpiProfile.c" (12 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_GetOrCreateProfile (relocs.txt from:0x0205d7dc kind:load
 * to:0x02100d7c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100d7c-0x02100d8c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiProfileFileName[16] = "gpiProfile.c";
