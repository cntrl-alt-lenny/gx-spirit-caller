/* gGpiLoginResponseKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\response\\" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_AppendLoginRequest (relocs.txt from:0x02059720 kind:load
 * to:0x0210059c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210059c-0x021005a8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginResponseKey[12] = "\\response\\";
