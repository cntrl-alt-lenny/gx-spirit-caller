/* gGpiSearchUniqueNickReplyKey (12 bytes, 4-aligned): string constant.
 * "uniquenick" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205eb28 kind:load
 * to:0x02100ff0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100ff0-0x02100ffc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchUniqueNickReplyKey[12] = "uniquenick";
