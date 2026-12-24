#include "../game/ov005_local.h"

void Ov005_ClearTreeListPage(TreeList *list, int page) {
    if (list->width == 0 || list->height == 0) {
        return;
    }
    if (list->tiles[page] == 0) {
        return;
    }
    MIi_CpuClearFast(0, (void *)list->tiles[page], list->width * list->height * TILE_SIZE);
}
