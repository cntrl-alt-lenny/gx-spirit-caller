/* gGsServerListBufferLengthAssert (24 bytes, 4-aligned): string constant.
 * "slist->inbufferlen >= 0" (23 chars + NUL).
 * Reader(s): GsServerList_ProcessListUpdates (relocs.txt from:0x020698f0 kind:load
 * to:0x02101d98).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101d98-0x02101db0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsServerListBufferLengthAssert[24] = "slist->inbufferlen >= 0";
