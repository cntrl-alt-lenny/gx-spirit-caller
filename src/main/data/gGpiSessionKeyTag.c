/* gGpiSessionKeyTag (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\sesskey\\" (9 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_DeleteBuddy (relocs.txt from:0x02056a14 kind:load
 * to:0x020fff84); Gpi_AppendBuddyMessage (relocs.txt from:0x02056d0c kind:load
 * to:0x020fff84); Gpi_AppendBuddyAuthorisation (relocs.txt from:0x020577c8 kind:load
 * to:0x020fff84).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fff84-0x020fff90.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSessionKeyTag[12] = "\\sesskey\\";
