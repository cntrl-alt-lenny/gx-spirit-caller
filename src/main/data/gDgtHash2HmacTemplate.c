/* gDgtHash2HmacTemplate (24 bytes, main .data, cm-restock-carve-7): opaque 6-word array,
 * real ROM bytes verified via extract/eur/arm9/arm9.bin + cross-checked
 * against config/eur/arm9/relocs.txt for every relocated word (0/6
 * words are relocations to other main addresses, annotated per-word below).
 * Reader: DGT_Hash2CalcHmac.s (opaque .word literal load)
 */

unsigned int gDgtHash2HmacTemplate[6] = {
    0x00000014,
    0x00000040,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
};
