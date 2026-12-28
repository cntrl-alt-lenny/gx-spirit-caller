/* gGpiSearchSkipKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\skip\\" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205eac0 kind:load
 * to:0x02100f04).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100f04-0x02100f0c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchSkipKey[8] = "\\skip\\";
