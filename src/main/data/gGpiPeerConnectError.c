/* gGpiPeerConnectError (28 bytes, 4-aligned): string constant.
 * "Error connecting to a peer." (27 chars + NUL).
 * Reader(s): Gpi_ConnectPeer (relocs.txt from:0x0205c6d4 kind:load
 * to:0x02100bc8); Gpi_UpdatePeerConnection (relocs.txt from:0x0205d48c kind:load
 * to:0x02100bc8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100bc8-0x02100be4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerConnectError[28] = "Error connecting to a peer.";
