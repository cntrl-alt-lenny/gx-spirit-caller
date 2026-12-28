/* gGpiNicksCommand (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\nicks\\" (7 chars + NUL).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205eac8 kind:load
 * to:0x02100f14).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100f14-0x02100f1c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiNicksCommand[8] = "\\nicks\\";
