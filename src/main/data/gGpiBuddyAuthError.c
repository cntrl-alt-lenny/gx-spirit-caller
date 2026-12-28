/* gGpiBuddyAuthError (36 bytes, 4-aligned): string constant.
 * "Error getting buddy authorization." (34 chars + NUL, zero-padded to 36
 * bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_UpdatePeerConnection (relocs.txt from:0x0205d4ac kind:load
 * to:0x02100d30).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100d30-0x02100d54.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBuddyAuthError[36] = "Error getting buddy authorization.";
