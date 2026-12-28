#include "game/display_tables.h"

/* gG3dBillboardRotation (36 bytes, main .data, cm-restock-carve-7): opaque 9-word array,
 * real ROM bytes verified via extract/eur/arm9/arm9.bin + cross-checked
 * against config/eur/arm9/relocs.txt for every relocated word (0/9
 * words are relocations to other main addresses, annotated per-word below).
 * Reader: NNSi_G3dFuncSbc_BB (opaque .word literal load)
 */

int gG3dBillboardRotation[9] = {
    0x00001000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00001000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00001000,
};
