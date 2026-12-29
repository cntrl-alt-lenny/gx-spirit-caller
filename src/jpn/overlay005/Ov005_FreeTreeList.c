#include "../game/ov005_local.h"

void Ov005_FreeTreeList(TreeList *list) {
    if (list->rowIds) {
        Memory_FreeBlock(list->rowIds);
        list->rowIds = 0;
    }
    if (list->rowAreas) {
        Memory_FreeBlock(list->rowAreas);
        list->rowAreas = 0;
    }
    if (list->rows) {
        Memory_FreeBlock(list->rows);
        list->rows = 0;
    }
    if (list->icons) {
        Memory_FreeBlock(list->icons);
        list->icons = 0;
    }
}
