/* gGpiUnsolicitedMessageLog (48 bytes, 4-aligned): string constant.
 * "Received an unrecognized, unsolicited message.\n" (47 chars + NUL).
 * Reader(s): Gpi_ProcessServerMessages (relocs.txt from:0x0205658c kind:load
 * to:0x020ffee8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffee8-0x020fff18.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiUnsolicitedMessageLog[48] = "Received an unrecognized, unsolicited message.\n";
