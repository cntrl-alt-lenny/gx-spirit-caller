/* gGpiLoginFirewallField (12 bytes, 4-aligned): GameSpy-style key/value protocol token.
 * "\\firewall\\1" (11 chars + NUL). Reader(s): No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x021004c8-0x021004d4. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginFirewallField[12] = "\\firewall\\1";
