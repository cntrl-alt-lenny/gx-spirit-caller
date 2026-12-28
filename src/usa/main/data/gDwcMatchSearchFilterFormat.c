/* gDwcMatchSearchFilterFormat (88 bytes, 4-aligned): OS_SPrintf-style format string. "%s = %d and %s
 * != %u and maxplayers = %d and numplayers < %d and %s = %d and %s != %s" (85 chars + NUL, zero-padded
 * to 88 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this
 * span (plain text, not pointers) -- relocs.txt cross-checked over 0x020ff90c-0x020ff964. Not const:
 * ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchSearchFilterFormat[88] = "%s = %d and %s != %u and maxplayers = %d and numplayers < %d and %s = %d and %s != %s";
