/* gGpiNoSearchCriteriaError (20 bytes, 4-aligned): string constant.
 * "No search criteria." (19 chars + NUL).
 * Reader(s): Gpi_StartProfileSearch (relocs.txt from:0x0205fa2c kind:load
 * to:0x021010d4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021010d4-0x021010e8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiNoSearchCriteriaError[20] = "No search criteria.";
