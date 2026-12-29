/* gGt2CallbackConnectionAssertText (12 bytes, 4-aligned): string constant.
 * "connection" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gt2_RunReceiveFilter (relocs.txt from:0x0206189c kind:load
 * to:0x021014f4); Gt2_RunSendFilter (relocs.txt from:0x020619ac kind:load
 * to:0x021014f4); Gt2_NotifyPingTime (relocs.txt from:0x02061a84 kind:load
 * to:0x021014f4); +3 more reader(s), same relocs.txt to:0x021014f4.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021014f4-0x02101500.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2CallbackConnectionAssertText[12] = "connection";
