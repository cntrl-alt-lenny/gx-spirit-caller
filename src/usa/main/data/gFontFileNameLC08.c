/* gFontFileNameLC08 (8 bytes, 4-aligned): string constant "LC08" (likely a font/point-size tag; not
 * otherwise traced, out of this wave's scope). "LC08" (4 chars + NUL, zero-padded to 8 bytes
 * (automatic from array size > literal length)). `data_worklist.py` reports 0 readers for this symbol
 * because its reader-count only follows relocations whose SOURCE resolves to a known FUNCTION
 * (analyze_symbols. build_call_graph); a load sourced from another DATA symbol (this table) is dropped
 * into unresolved_loads and never counted -- the symbol is not actually reader-less, the counting
 * method has a blind spot. `gFontFileNames.s`'s explicit `.extern` list disproved that -- it names all
 * four, so each keeps its own top-level declaration here instead). No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x020c3bc8-0x020c3bd0. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gFontFileNameLC08[8] = "LC08";
