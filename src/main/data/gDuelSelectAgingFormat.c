/* gDuelSelectAgingFormat (20 bytes, main .data, cm-restock-carve-7): opaque 5-word array,
 * real ROM bytes verified via extract/eur/arm9/arm9.bin + cross-checked
 * against config/eur/arm9/relocs.txt for every relocated word (0/5
 * words are relocations to other main addresses, annotated per-word below).
 * Reader: Duel_RunSelectScene.s (opaque .word literal load; same reader as gDuelSelectPlayerLineFormat)
 */

unsigned int gDuelSelectAgingFormat[5] = {
    0x5b814783,
    0x93835783,
    0x82834f83,
    0x68835b81,
    0x0073253a,
};
