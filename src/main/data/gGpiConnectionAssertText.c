/* gGpiConnectionAssertText (20 bytes, 4-aligned): string constant.
 * "iconnection != NULL" (19 chars + NUL).
 * Reader(s): Gpi_QueueError (relocs.txt from:0x020586b8 kind:load
 * to:0x021002b4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021002b4-0x021002c8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectionAssertText[20] = "iconnection != NULL";
