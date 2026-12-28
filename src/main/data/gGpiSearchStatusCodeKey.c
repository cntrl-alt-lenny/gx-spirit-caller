/* gGpiSearchStatusCodeKey (12 bytes, 4-aligned): string constant.
 * "statuscode" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205f80c kind:load
 * to:0x02101068).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101068-0x02101074.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchStatusCodeKey[12] = "statuscode";
