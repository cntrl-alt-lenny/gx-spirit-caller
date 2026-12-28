/* gGpiInvalidProfileError (20 bytes, 4-aligned): string constant.
 * "Invalid profile." (16 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Gpi_DeleteBuddy (relocs.txt from:0x02056a0c kind:load
 * to:0x020fff64); Gpi_AuthoriseBuddy (relocs.txt from:0x02056b34 kind:load
 * to:0x020fff64).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fff64-0x020fff78.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiInvalidProfileError[20] = "Invalid profile.";
