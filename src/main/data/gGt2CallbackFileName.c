/* gGt2CallbackFileName (16 bytes, 4-aligned): string constant.
 * "gt2Callback.c" (13 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gt2_HandleUnknownSender (relocs.txt from:0x02061668 kind:load
 * to:0x021014e4); Gt2_NotifyPacket (relocs.txt from:0x02061794 kind:load
 * to:0x021014e4); Gt2_RunReceiveFilter (relocs.txt from:0x020618a0 kind:load
 * to:0x021014e4); +7 more reader(s), same relocs.txt to:0x021014e4.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021014e4-0x021014f4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2CallbackFileName[16] = "gt2Callback.c";
