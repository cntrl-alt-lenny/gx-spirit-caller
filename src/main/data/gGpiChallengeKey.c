/* gGpiChallengeKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\challenge\\" (11 chars + NUL).
 * Reader(s): Gpi_HandleLoginReply (relocs.txt from:0x020590ac kind:load
 * to:0x02100408); Gpi_AppendLoginRequest (relocs.txt from:0x02059704 kind:load
 * to:0x02100408).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100408-0x02100414.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiChallengeKey[12] = "\\challenge\\";
