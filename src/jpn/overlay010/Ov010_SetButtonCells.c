#include "../game/ov010_core.h"

void Ov010_SetButtonCells(TouchButton *button, CellBank *cellBank, u16 *cells) {
    int i;

    for (i = 0; i < 2; i++) {
        button->cells[i] = (int)NNS_G2dGetCellDataByIdx(cellBank, *cells++);
    }
}
