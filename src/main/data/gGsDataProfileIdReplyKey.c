/* gGsDataProfileIdReplyKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\getpidr\\" (9 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): GsData_DispatchReply (relocs.txt from:0x020608a8 kind:load
 * to:0x02101388).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101388-0x02101394.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsDataProfileIdReplyKey[12] = "\\getpidr\\";
