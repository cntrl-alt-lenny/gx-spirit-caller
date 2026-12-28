/* gNoPersonScriptPath (32 bytes, 4-aligned): string constant.
 * "BSC/SYSMSG_STR_NO_PERSON.bysc" (29 chars + NUL, zero-padded to 32 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Story_PrepareScript (relocs.txt from:0x0201c998 kind:load
 * to:0x020c5d90).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c5d90-0x020c5db0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gNoPersonScriptPath[32] = "BSC/SYSMSG_STR_NO_PERSON.bysc";
