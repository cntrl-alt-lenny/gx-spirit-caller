#include "../game/ov005_local.h"

/* Walks through the tree with a cursor for each level; keeps the number until a state changes. */
int Ov005_CountShownItems(Tree *tree, int levels) {
    int level = 0;
    ChildCursor *cursors;
    int *ids;
    int count = 0;
    ChildCursor *cursor;

    if (!tree->changed) {
        return tree->shownCount;
    }
    cursors = Memory_AllocForGroup(levels * sizeof(ChildCursor), 4, 0);
    ids = Memory_AllocForGroup(levels * sizeof(int), 4, 0);
    ids[0] = Ov005_GetFirstChild(tree, 0, cursors);
    while (ids[level] != 0 || level > 0) {
        if (Ov005_GetItemState(tree, ids[level], ITEM_SHOWN)) {
            count++;
            if (Ov005_GetChildCount(tree, ids[level])
                && Ov005_GetItemState(tree, ids[level], ITEM_OPEN)) {
                level++;
                ids[level] = Ov005_GetFirstChild(tree, ids[level - 1], &cursors[level]);
                continue;
            }
        }
        cursor = &cursors[level];
        ids[level] = Ov005_GetNextChild(tree, cursor);
        if (ids[level] == 0) {
            do {
                if (level <= 0) {
                    break;
                }
                cursor--;
                level--;
                ids[level] = Ov005_GetNextChild(tree, cursor);
            } while (ids[level] == 0);
        }
    }
    tree->shownCount = count;
    tree->changed = 0;
    Memory_FreeBlock(ids);
    Memory_FreeBlock(cursors);
    return count;
}
