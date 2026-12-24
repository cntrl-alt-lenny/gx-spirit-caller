#include "../game/ov010_core.h"

void Ov010_SetScrollBarCells(RangeScrollBar *bar, CellBank *cellBank, u16 *cells) {
    int i;

    for (i = 0; i < BAR_CELLS; i++) {
        bar->cells[i] = (int)NNS_G2dGetCellDataByIdx(cellBank, *cells++);
    }
}
