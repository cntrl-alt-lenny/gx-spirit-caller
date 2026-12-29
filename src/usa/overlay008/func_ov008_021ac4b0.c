#include "../game/ov008_core.h"

/* The cursor around the pack in a column. Up to six columns share 240 pixels. */
void Ov008_DrawListCursor(int column) {
    u32 columns = gOv008_Shop.packCount;
    int half;

    if (columns > COLUMNS) {
        columns = COLUMNS;
    }
    half = 240 / (int)(columns << 1);
    Ov008_DrawPackCursor(column * (half << 1) + half - 10, 34);
}
