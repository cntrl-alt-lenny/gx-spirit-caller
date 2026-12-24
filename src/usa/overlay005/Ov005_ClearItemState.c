#include "../game/ov005_core.h"

void Ov005_ClearItemState(Tree *tree, int id, int state) {
    tree->states[id] &= ~state;
    tree->changed = 1;
}
