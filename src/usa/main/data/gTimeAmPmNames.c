/* gTimeAmPmNames (8 bytes, 4-aligned): string constant. "AM|PM" (5 chars + NUL, zero-padded to 8 bytes
 * (automatic from array size > literal length)). No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x0210276c-0x02102774.
 */
char gTimeAmPmNames[8] = "AM|PM";
