#include "../game/ov005_core.h"

void Ov005_SetItemValueAndGroup(Tree *tree, int id, int value, int group) {
    TreeItem *item = &tree->items[id];

    item->value = value;
    item->group = group;
}
