#include "../game/ov005_local.h"

/* The walk through the tree is the one of Ov005_CountShownItems. */
void Ov005_ReadTreeRows(TreeList *list) {
    int level = 0;
    ChildCursor *cursors;
    int *ids;
    ListRow *row;
    int icon1, icon2;

    row = list->rows;
    cursors = Memory_AllocForGroup(list->levels * sizeof(ChildCursor), 4, 0);
    ids = Memory_AllocForGroup(list->levels * sizeof(int), 4, 0);
    ids[0] = Ov005_GetFirstChild(list->tree, 0, cursors);
    while (ids[level] != 0 || level > 0) {
        if (Ov005_GetItemState(list->tree, ids[level], ITEM_SHOWN)) {
            row->text = list->getRow(ids[level], &icon1, &icon2);
            row->id = ids[level];
            row->icons[0] = icon1;
            row->icons[1] = icon2;
            row->level = level;
            row->drawnY = -1;
            row++;
            if (Ov005_GetChildCount(list->tree, ids[level])
                && Ov005_GetItemState(list->tree, ids[level], ITEM_OPEN)) {
                level++;
                ids[level] = Ov005_GetFirstChild(list->tree, ids[level - 1], cursors + level);
                continue;
            }
        }
        {
            ChildCursor *cursor = cursors + level;

            ids[level] = Ov005_GetNextChild(list->tree, cursor);
            if (ids[level] == 0) {
                do {
                    if (level <= 0) {
                        break;
                    }
                    cursor--;
                    level--;
                    ids[level] = Ov005_GetNextChild(list->tree, cursor);
                } while (ids[level] == 0);
            }
        }
    }
    row->id = 0;
    row->level = 0;
    row->text = 0;
    Ov005_ClearTreeListPage(list, list->page);
    Memory_FreeBlock(ids);
    Memory_FreeBlock(cursors);
}
