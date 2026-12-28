/* gWhUnknownStateFormat (24 bytes, 4-aligned): OS_SPrintf-style format string.
 * "unknown state %d, %s\n" (21 chars + NUL, zero-padded to 24 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Wh_OnChildEvent (relocs.txt from:0x0201ff28 kind:load
 * to:0x020c6744).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6744-0x020c675c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhUnknownStateFormat[24] = "unknown state %d, %s\n";
