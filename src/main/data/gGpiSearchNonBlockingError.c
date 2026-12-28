/* gGpiSearchNonBlockingError (52 bytes, 4-aligned): string constant.
 * "There was an error making a socket non-blocking." (48 chars + NUL,
 * zero-padded to 52 bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_ConnectSearchServer (relocs.txt from:0x0205fd78 kind:load
 * to:0x02101110).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101110-0x02101144.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchNonBlockingError[52] = "There was an error making a socket non-blocking.";
