/* gGpiDisconnectedError (48 bytes, 4-aligned): string constant.
 * "The connection has already been disconnected." (45 chars + NUL,
 * zero-padded to 48 bytes (automatic from array size > literal length)).
 * Reader(s): Gp_SendBuddyMessage (relocs.txt from:0x02055418 kind:load
 * to:0x020ffc10); Gp_SetStatus (relocs.txt from:0x02055634 kind:load
 * to:0x020ffc10); Gp_DeleteBuddy (relocs.txt from:0x020556c4 kind:load
 * to:0x020ffc10); +5 more reader(s), same relocs.txt to:0x020ffc10.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffc10-0x020ffc40.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiDisconnectedError[48] = "The connection has already been disconnected.";
