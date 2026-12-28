/* gGsDataSetReplyKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\setpdr\\" (8 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): GsData_DispatchReply (relocs.txt from:0x020608b0 kind:load
 * to:0x021013a0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021013a0-0x021013ac.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsDataSetReplyKey[12] = "\\setpdr\\";
