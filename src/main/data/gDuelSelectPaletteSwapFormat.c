/* gDuelSelectPaletteSwapFormat (24 bytes, main .data, cm-restock-carve-7): opaque 6-word array,
 * real ROM bytes verified via extract/eur/arm9/arm9.bin + cross-checked
 * against config/eur/arm9/relocs.txt for every relocated word (0/6
 * words are relocations to other main addresses, annotated per-word below).
 * Reader: Duel_RunSelectScene.s (opaque .word literal load)
 */

unsigned int gDuelSelectPaletteSwapFormat[6] = {
    0x8c837083,
    0x67836283,
    0x5b814983,
    0x5b816f83,
    0xd691b78d,
    0x0073253a,
};
