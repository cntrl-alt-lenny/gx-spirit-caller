/* gGpiInvalidOperationTypeAssertText (4 bytes, 4-aligned): string constant.
 * "0" (1 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): Gpi_DispatchOperationReply (relocs.txt from:0x0205bcc0 kind:load
 * to:0x02100ad4); Gpi_QueueOperationResult (relocs.txt from:0x0205c254 kind:load
 * to:0x02100ad4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100ad4-0x02100ad8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiInvalidOperationTypeAssertText[4] = "0";
