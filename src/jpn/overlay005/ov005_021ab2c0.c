#include "../game/ov005_core.h"

int Ov005_GetItemValue(Tree *tree, int id) {
    return tree->items[id].value;
}
