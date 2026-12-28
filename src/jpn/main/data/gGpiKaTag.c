/* gGpiKaTag (8 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\ka\\" (4 chars + NUL,
 * zero-padded to 8 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020ffe00-0x020ffe08. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiKaTag[8] = "\\ka\\";
