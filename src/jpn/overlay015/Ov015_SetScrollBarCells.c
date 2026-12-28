#include "../game/ov015_core.h"

void Ov015_SetScrollBarCells(RangeScrollBar *bar, CellBank *cellBank, u16 *cells) {
    int i;

    for (i = 0; i < BAR_CELLS; i++) {
        bar->cells[i] = NNS_G2dGetCellDataByIdx(cellBank, *cells++);
    }
}
