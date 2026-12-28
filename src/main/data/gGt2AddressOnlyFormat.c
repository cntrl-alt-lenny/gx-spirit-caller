/* gGt2AddressOnlyFormat (4 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%s" (2 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): Gt2_FormatEndpoint (relocs.txt from:0x02065044 kind:load
 * to:0x02101590).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101590-0x02101594.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2AddressOnlyFormat[4] = "%s";
