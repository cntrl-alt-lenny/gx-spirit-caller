/* data_020ffcd0 (16 bytes, 4-aligned): string constant.
 * "Invalid status." (15 chars + NUL).
 * Reader(s): Gp_GetBuddyStatus (relocs.txt from:0x020558e8 kind:load
 * to:0x020ffcd0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffcd0-0x020ffce0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (data_ov008_021b275c.c).
 */
char data_020ffcd0[16] = "Invalid status.";
