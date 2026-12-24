#include "../game/ov005_core.h"

int Ov005_GetItemParent(Tree *tree, int id) {
    return tree->items[id].parent;
}
