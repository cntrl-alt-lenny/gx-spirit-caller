#include "game/display_tables.h"

/* gG3dPrjMapTexMtx (64 bytes, main .data, cm-restock-carve-7): opaque 16-word array,
 * real ROM bytes verified via extract/eur/arm9/arm9.bin + cross-checked
 * against config/eur/arm9/relocs.txt for every relocated word (0/16
 * words are relocations to other main addresses, annotated per-word below).
 * Reader: NNSi_G3dFuncSbc_PRJMAP (opaque .word literal load)
 */

int gG3dPrjMapTexMtx[16] = {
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
    0x00010000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00010000,
};
