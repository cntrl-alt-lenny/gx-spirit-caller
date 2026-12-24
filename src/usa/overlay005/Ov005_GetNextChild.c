#include "../game/ov005_core.h"

int Ov005_GetNextChild(Tree *tree, ChildCursor *cursor) {
    TreeItem *item = cursor->next;

    if (item == cursor->first) {
        cursor->first = 0;
        cursor->next = 0;
        return 0;
    }
    cursor->next = &tree->items[item->next];
    return item->id;
}
