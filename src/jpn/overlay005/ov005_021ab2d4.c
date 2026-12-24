#include "../game/ov005_core.h"

int Ov005_GetItemGroup(Tree *tree, int id) {
    return tree->items[id].group;
}
