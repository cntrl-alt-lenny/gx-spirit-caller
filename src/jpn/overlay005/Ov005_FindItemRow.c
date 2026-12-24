#include "../game/ov005_core.h"

int Ov005_FindItemRow(TreeList *list, int id) {
    ListRow *row = list->rows;
    int i = 0;

    while (i < Ov005_GetTreeItemCount(list->tree)) {
        if (row->id == id) {
            return i;
        }
        i++;
        row++;
    }
    return -1;
}
