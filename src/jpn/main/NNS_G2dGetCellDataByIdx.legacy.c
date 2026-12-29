#include <nnsys/g2d.h>
#include "../game/library_objects.h"

void *NNS_G2dGetCellDataByIdx(G2dCellBank *table, unsigned int index) {
    if (index >= table->cellCount) {
        return 0;
    }
    if (table->flags & 1) {
        return table->cells + (index << 4);
    }
    return table->cells + (index << 3);
}
