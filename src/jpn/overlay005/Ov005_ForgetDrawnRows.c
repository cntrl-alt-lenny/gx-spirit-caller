#include "../game/ov005_local.h"

/* After lines were cleared: the rows that touched them, except one, have to be drawn again. */
void Ov005_ForgetDrawnRows(TreeList *list, int y, int except, int height) {
    ListRow *row = list->rows;

    if (row->id == 0) {
        return;
    }
    {
        int end = y + height;

        y -= 16;
        do {
            if (row->id != except) {
                short drawnY = row->drawnY;

                if (drawnY >= 0 && drawnY > y && drawnY < end) {
                    row->drawnY = -1;
                }
            }
            row++;
        } while (row->id != 0);
    }
}
