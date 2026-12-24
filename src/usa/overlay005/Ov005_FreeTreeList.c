#include "../game/ov005_local.h"

void Ov005_FreeTreeList(TreeList *list) {
    if (list->rowIds) {
        Task_InvokeLocked(list->rowIds);
        list->rowIds = 0;
    }
    if (list->rowAreas) {
        Task_InvokeLocked(list->rowAreas);
        list->rowAreas = 0;
    }
    if (list->rows) {
        Task_InvokeLocked(list->rows);
        list->rows = 0;
    }
    if (list->icons) {
        Task_InvokeLocked(list->icons);
        list->icons = 0;
    }
}
