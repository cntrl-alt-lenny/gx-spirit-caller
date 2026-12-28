/* gAssertFailureFormat (56 bytes, 4-aligned): OS_SPrintf-style format string. "Assertion (%s) failed
 * in \"%s\", function \"%s\", line %d\n" (54 chars + NUL, zero-padded to 56 bytes (automatic from
 * array size > literal length)). Reader(s): No outgoing relocs in this span (plain text, not pointers)
 * -- relocs.txt cross-checked over 0x0210271c-0x02102754. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gAssertFailureFormat[56] = "Assertion (%s) failed in \"%s\", function \"%s\", line %d\n";
