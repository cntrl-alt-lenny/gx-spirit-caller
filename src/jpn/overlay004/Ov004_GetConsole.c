#include "../game/ov004_core.h"

#define LETS_OTHERS_IN 1                    /* FoundConsole.flags */

/* Fills a row of the list. Returns 0 if there is no such console. */
int Ov004_GetConsole(int index, ListRow *row) {
    FoundConsole *console = Wireless_GetParent(index);

    if (console != 0) {
        if (row != 0) {
            Copy32(&console->row, row, sizeof(ListRow));
            if (row->kind == ROW_FREE && (console->flags & LETS_OTHERS_IN) == 0) {
                row->kind = ROW_STANDBY;
            }
        }
        return 1;
    }
    if (row != 0) {
        Fill32(0, row, sizeof(ListRow));
    }
    return 0;
}
