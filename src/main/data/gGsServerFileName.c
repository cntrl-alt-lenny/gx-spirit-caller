/* gGsServerFileName (12 bytes, 4-aligned): string constant.
 * "sb_server.c" (11 chars + NUL).
 * Reader(s): GsServer_GetStringField (relocs.txt from:0x02068b18 kind:load
 * to:0x02101d70).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101d70-0x02101d7c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsServerFileName[12] = "sb_server.c";
