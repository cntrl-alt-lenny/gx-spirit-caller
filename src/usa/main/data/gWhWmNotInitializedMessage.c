/* gWhWmNotInitializedMessage (20 bytes, 4-aligned): string constant. "WM not Initialized\n" (19 chars
 * + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020c674c-0x020c6760. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhWmNotInitializedMessage[20] = "WM not Initialized\n";
