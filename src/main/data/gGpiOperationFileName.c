/* gGpiOperationFileName (16 bytes, 4-aligned): string constant.
 * "gpiOperation.c" (14 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_DispatchOperationReply (relocs.txt from:0x0205bcc4 kind:load
 * to:0x02100ad8); Gpi_FreeOperation (relocs.txt from:0x0205be5c kind:load
 * to:0x02100ad8); Gpi_QueueOperationResult (relocs.txt from:0x0205c240 kind:load
 * to:0x02100ad8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100ad8-0x02100ae8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiOperationFileName[16] = "gpiOperation.c";
