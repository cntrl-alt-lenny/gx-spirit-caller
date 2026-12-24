/* data_020c6484 (4 bytes, 4-aligned): string constant.
 * "N/A" (3 chars + NUL).
 * Reader(s): Wh_GetErrorName (relocs.txt from:0x0201f118 kind:load
 * to:0x020c6484); Wh_GetEventName (relocs.txt from:0x0201f134 kind:load
 * to:0x020c6484).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6484-0x020c6488.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (data_ov008_021b275c.c).
 */
char data_020c6484[4] = "N/A";
