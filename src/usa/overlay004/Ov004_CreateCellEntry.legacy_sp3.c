#include "ov004_wifi.h"

/* Makes a sprite from a cell of a single entry, among the first 64. */
UiOam *Ov004_CreateCellEntry(int display, int cell) {
    UiOam empty;
    UiOam *oam;

    oam = Ov004_AllocOamEntry(display, &empty);
    Ov004_CopyCell(display, cell, oam);
    return oam;
}
