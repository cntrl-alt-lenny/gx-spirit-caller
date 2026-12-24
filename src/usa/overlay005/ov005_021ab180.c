#include "../game/ov005_core.h"

int Ov005_GetChildCount(Tree *tree, int id) {
    return tree->items[id].children;
}
