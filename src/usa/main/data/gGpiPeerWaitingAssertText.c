/* gGpiPeerWaitingAssertText (32 bytes, 4-aligned): string constant. "peer->state == GPI_PEER_WAITING"
 * (31 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x02100bf0-0x02100c10. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerWaitingAssertText[32] = "peer->state == GPI_PEER_WAITING";
