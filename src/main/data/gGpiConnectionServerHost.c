/* gGpiConnectionServerHost (64 bytes, main .data, cm-restock-carve-7): opaque 16-word array,
 * real ROM bytes verified via extract/eur/arm9/arm9.bin + cross-checked
 * against config/eur/arm9/relocs.txt for every relocated word (0/16
 * words are relocations to other main addresses, annotated per-word below).
 * Reader: Gpi_OpenConnectionSockets.s (opaque .word literal load)
 */

unsigned int gGpiConnectionServerHost[16] = {
    0x6d637067,
    0x2e73672e,
    0x746e696e,
    0x6f646e65,
    0x69666977,
    0x74656e2e,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
};
