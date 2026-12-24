#include "../game/ov005_core.h"

/* Looks through the items behind the given one, and from the start again behind the last. */
int Ov005_GetFirstChild(Tree *tree, int id, ChildCursor *cursor) {
    TreeItem *item = tree->items + id;
    TreeItem *items = tree->items;
    TreeFile *header = tree->header;
    int last;

    if (item->children == 0) {
        return 0;
    }
    last = header->count;
    do {
        if (item->id == last) {
            item = items;
        } else {
            item++;
        }
    } while (item->parent != id && item->id != id);
    cursor->first = item;
    cursor->next = tree->items + item->next;
    return item->id;
}
