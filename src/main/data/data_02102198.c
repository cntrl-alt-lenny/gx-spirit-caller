/* data_02102198 (20 bytes, main .data, cm-restock-carve-7): opaque 5-word array,
 * real ROM bytes verified via extract/eur/arm9/arm9.bin + cross-checked
 * against config/eur/arm9/relocs.txt for every relocated word (2/5
 * words are relocations to other main addresses, annotated per-word below).
 * Reader: NNS_G2dApplyOamManagerToHW.s (opaque .word literal load)
 */

unsigned int data_02102198[5] = {
    0x0207f4e8,  /* -> func_0207f4e8 */
    0x0207f4f8,  /* -> func_0207f4f8 */
    0x00000000,
    0x00000000,
    0x00000000,
};
